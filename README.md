# Hackathon 2026
## Install prerequisites (Ubuntu 24.04)
```
sudo apt install build-essential cmake ninja-build git curl zip unzip tar pkg-config nasm
```
## Setup vcpkg
```
git clone https://github.com/microsoft/vcpkg.git
cd vcpkg/
./bootstrap-vcpkg.sh
```
## Setup environment variables and launch VSCode (use presests from the repo)
```
export VCPKG_ROOT="/mnt/workspace/vcpkg"
export PATH="$PATH:$VCPKG_ROOT"
code /mnt/workspace/hackathon2026 &
```
