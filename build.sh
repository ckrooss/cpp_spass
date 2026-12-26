export PATH="/opt/homebrew/opt/llvm/bin:$PATH"
export LDFLAGS="-L/opt/homebrew/opt/llvm/lib"
export CMAKE_PREFIX_PATH="/opt/homebrew/opt/llvm"
export CPPFLAGS="-I/opt/homebrew/opt/llvm/include"
export CPM_SOURCE_CACHE="/Users/chris/.cache/CPM"
export CC=clang
export CXX=clang++

rm -rf build

cmake --fresh --preset debug
cmake --build --preset debug
