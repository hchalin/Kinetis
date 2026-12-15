#!/usr/bin/env bash
set -euo pipefail

readonly CHRONO_VERSION="10.0.0"
readonly CHRONO_COMMIT="94fc98ae6f7f2bdcaf4ea8d34ee0892409ac9810"
readonly EIGEN_VERSION="3.4.0"
readonly EIGEN_COMMIT="3147391d946bb4b6c68edd901f2add6ac1f31f8c"

ROOT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
DEPS_DIR="${ROOT_DIR}/build/deps"
SOURCE_DIR="${DEPS_DIR}/src"
BUILD_DIR="${DEPS_DIR}/build"
INSTALL_PREFIX="${DEPS_DIR}/install"

usage() {
    cat <<'EOF'
Usage:
  ./bootstrap-macos.sh --build-dependencies
  ./bootstrap-macos.sh --help

Builds pinned Eigen and Project Chrono source into build/deps/install.
No package manager is invoked and nothing is installed system-wide.
EOF
}

if [[ "${1:-}" == "--help" ]]; then
    usage
    exit 0
fi

if [[ "${1:-}" != "--build-dependencies" || "$#" -ne 1 ]]; then
    usage >&2
    exit 2
fi

if [[ "$(uname -s)" != "Darwin" ]]; then
    echo "This bootstrap script supports macOS only." >&2
    exit 1
fi

for tool in cmake git ninja xcrun; do
    if ! command -v "$tool" >/dev/null 2>&1; then
        echo "Missing required tool '$tool'. Install it using your preferred method, then retry." >&2
        exit 1
    fi
done

for tool in metal metallib; do
    if ! xcrun --find "$tool" >/dev/null 2>&1; then
        echo "Apple's '$tool' tool is unavailable. Install/select Xcode with the macOS Metal toolchain." >&2
        exit 1
    fi
done

fetch_pinned_source() {
    local name="$1"
    local url="$2"
    local commit="$3"
    local destination="${SOURCE_DIR}/${name}"

    if [[ -e "$destination" ]]; then
        if [[ ! -d "${destination}/.git" ]]; then
            echo "Refusing to overwrite existing non-Git path: ${destination}" >&2
            exit 1
        fi

        local current_commit
        current_commit="$(git -C "$destination" rev-parse HEAD)"
        if [[ "$current_commit" != "$commit" ]] ||
           [[ -n "$(git -C "$destination" status --porcelain)" ]]; then
            echo "Refusing to change existing or modified source tree: ${destination}" >&2
            echo "Expected clean commit ${commit}; move the tree aside to let bootstrap fetch a fresh copy." >&2
            exit 1
        fi
        echo "Using pinned ${name} source at ${commit}."
        return
    fi

    mkdir -p "$SOURCE_DIR"
    git clone --filter=blob:none --no-checkout "$url" "$destination"
    git -C "$destination" fetch --depth 1 origin "$commit"
    git -C "$destination" checkout --detach "$commit"
}

echo "Building pinned dependencies locally under: ${INSTALL_PREFIX}"
echo "Eigen ${EIGEN_VERSION} (${EIGEN_COMMIT})"
echo "Project Chrono ${CHRONO_VERSION} (${CHRONO_COMMIT})"
echo "This may download and compile source; no system-wide files will be changed."

fetch_pinned_source "eigen" "https://gitlab.com/libeigen/eigen.git" "$EIGEN_COMMIT"
fetch_pinned_source "chrono" "https://github.com/projectchrono/chrono.git" "$CHRONO_COMMIT"

mkdir -p "$BUILD_DIR/eigen" "$BUILD_DIR/chrono" "$INSTALL_PREFIX"

cmake -S "${SOURCE_DIR}/eigen" -B "${BUILD_DIR}/eigen" -G Ninja \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_INSTALL_PREFIX="$INSTALL_PREFIX" \
    -DBUILD_TESTING=OFF \
    -DEIGEN_BUILD_DOC=OFF \
    -DEIGEN_BUILD_PKGCONFIG=OFF
cmake --build "${BUILD_DIR}/eigen" --target install --parallel

cmake -S "${SOURCE_DIR}/chrono" -B "${BUILD_DIR}/chrono" -G Ninja \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_INSTALL_PREFIX="$INSTALL_PREFIX" \
    -DCMAKE_PREFIX_PATH="$INSTALL_PREFIX" \
    -DBUILD_DEMOS=OFF \
    -DBUILD_TESTING=OFF \
    -DCH_ENABLE_MODULE_CASCADE=OFF \
    -DCH_ENABLE_MODULE_DEM=OFF \
    -DCH_ENABLE_MODULE_FEA=OFF \
    -DCH_ENABLE_MODULE_FEA_MULTIPHYSICS=OFF \
    -DCH_ENABLE_MODULE_FMI=OFF \
    -DCH_ENABLE_MODULE_FSI=OFF \
    -DCH_ENABLE_MODULE_IRRLICHT=OFF \
    -DCH_ENABLE_MODULE_MODAL=OFF \
    -DCH_ENABLE_MODULE_MULTICORE=OFF \
    -DCH_ENABLE_MODULE_MUMPS=OFF \
    -DCH_ENABLE_MODULE_PARDISO_MKL=OFF \
    -DCH_ENABLE_MODULE_PARSERS=OFF \
    -DCH_ENABLE_MODULE_PERIDYNAMICS=OFF \
    -DCH_ENABLE_MODULE_POSTPROCESS=OFF \
    -DCH_ENABLE_MODULE_PRECICE=OFF \
    -DCH_ENABLE_MODULE_PYTHON=OFF \
    -DCH_ENABLE_MODULE_ROBOT_MODELS=OFF \
    -DCH_ENABLE_MODULE_ROS=OFF \
    -DCH_ENABLE_MODULE_SENSOR=OFF \
    -DCH_ENABLE_MODULE_SYNCHRONO=OFF \
    -DCH_ENABLE_MODULE_VEHICLE=OFF \
    -DCH_ENABLE_MODULE_VEHICLE_MODELS=OFF \
    -DCH_ENABLE_MODULE_VSG=OFF
cmake --build "${BUILD_DIR}/chrono" --target install --parallel

printf '\nDependencies installed locally. Configure Kinetis with:\n'
printf '  cmake --preset debug -DCMAKE_PREFIX_PATH=%q\n' "$INSTALL_PREFIX"
printf '  cmake --build --preset debug\n'
