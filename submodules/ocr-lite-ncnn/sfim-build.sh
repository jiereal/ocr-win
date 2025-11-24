#!/usr/bin/env bash

sysOS=$(uname -s)
NUM_THREADS=1
if [ $sysOS == "Darwin" ]; then
  #echo "I'm MacOS"
  NUM_THREADS=$(sysctl -n hw.ncpu)
elif [ $sysOS == "Linux" ]; then
  #echo "I'm Linux"
  NUM_THREADS=$(grep ^processor /proc/cpuinfo | wc -l)
else
  echo "Other OS: $sysOS"
fi

# brew install p7zip
# brew install wget

# NCNN_VERSION="20221128"
# CPU_PKG_NAME="ncnn-20221128-macos1015"
# CV_VERSION=4.6.0
# CV_PKG_NAME=opencv-4.6.0-macos1015

# # 下载 ncnn 静态库
# cd ncnn-static
# wget https://github.com/benjaminwan/NcnnBuilder/releases/download/${NCNN_VERSION}/${CPU_PKG_NAME}.7z -O ${CPU_PKG_NAME}.7z
# 7z x ${CPU_PKG_NAME}.7z -aoa
# cd ..

# # 下载 openccv 静态库
# cd $ROOT/opencv-static
# wget https://github.com/RapidAI/OpenCVBuilder/releases/download/${CV_VERSION}/${CV_PKG_NAME}.7z -O ${CV_PKG_NAME}.7z
# 7z x ${CV_PKG_NAME}.7z -aoa
# cd ..

# 编译
rm -rf ${sysOS}-CLIB-CPU
mkdir -p ${sysOS}-CLIB-CPU
pushd ${sysOS}-CLIB-CPU
cmake -DCMAKE_CXX_COMPILER=`which clang++` -DCMAKE_C_COMPILER=`which clang` -DCMAKE_INSTALL_PREFIX=install -DCMAKE_BUILD_TYPE=Release -DOCR_OUTPUT="CLIB" -DOCR_VULKAN="CPU" ..
cmake --build . --config Release -j $NUM_THREADS
cmake --build . --config Release --target install
popd
