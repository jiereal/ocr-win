{
    "variables": {
        "arch%": "<!(node config.js arch <(target_arch))",
        "ocrlitecnn_dir%": "<!(node config.js ocrlitecnn_dir <(target_arch))",
        "platform_name%":  "<!(node config.js platform <(target_arch))",
    },
    "targets": [
        {
            'target_name': 'ocrlitencnn_sdk',
            'includes': [
                
            ],
            'include_dirs': [
                "<!(node -p \"require('node-addon-api').include\")",
                "<!(node -p \"require('node-addon-api').include_dir\")",
                "src",
                "src/util",
                # "src/node_util",
                "src/ocr"
            ],
            'defines': [
                'NODE_ADDON_API_CPP_EXCEPTIONS',
                'OCR_SDK_VERSION="<!(node -p \"require(\'./package.json\').version\")"'
            ],
            'sources': [
                "src/sdk_define.h",
                "src/framework.h",
                "src/pch.h",
                "src/pch.cpp",
                # "src/node_util/node_helper.h",
                # "src/node_util/node_helper.cpp",
                "src/util/func_callback_args_util.cpp",
                "src/util/func_callback_args_util.h",
                "src/util/im_callback_util.h",
                "src/util/sdk_util.h",
                "src/util/sdk_util.cpp",
                "src/util/sdk_util_win.cpp",
                "src/util/sdk_util_posix.cpp",
                "src/util/base_build_config.h",
                "src/util/base_file_util.h",
                "src/util/base_file_util.cpp",
                "src/util/base_file_util_win.cpp",
                "src/util/base_file_util_posix.cpp",
                "src/util/singleton.h",
                "src/util/string_util.h",
                "src/util/string_util.cpp",
                "src/Ocrlitencnn_sdk.cpp",
                "src/OcrDetectClass.h",
                "src/OcrDetectClass.cpp",
                "src/version.h"
            ],
            'conditions': [
                ['OS=="win"', {
                    'copies': [{
                        'destination': '<(PRODUCT_DIR)',
                        'files': []
                    }],
                    'defines': [
                        'WIN32',
                        'WIN32_LEAN_AND_MEAN',
                        'NODE_ADDON_API_CPP_EXCEPTIONS'
                    ],
                    'library_dirs': [

                    ],
                    'link_settings': {
                            'libraries': [
                                "<(ocrlitecnn_dir)/opencv-static/<(platform_name)/lib/IlmImf.lib",
                                "<(ocrlitecnn_dir)/opencv-static/<(platform_name)/lib/libjpeg-turbo.lib",
                                "<(ocrlitecnn_dir)/opencv-static/<(platform_name)/lib/libopenjp2.lib",
                                "<(ocrlitecnn_dir)/opencv-static/<(platform_name)/lib/libpng.lib",
                                "<(ocrlitecnn_dir)/opencv-static/<(platform_name)/lib/libtiff.lib",
                                "<(ocrlitecnn_dir)/opencv-static/<(platform_name)/lib/libwebp.lib",
                                "<(ocrlitecnn_dir)/opencv-static/<(platform_name)/lib/opencv_core460.lib",
                                "<(ocrlitecnn_dir)/opencv-static/<(platform_name)/lib/opencv_features2d460.lib",
                                "<(ocrlitecnn_dir)/opencv-static/<(platform_name)/lib/opencv_flann460.lib",
                                "<(ocrlitecnn_dir)/opencv-static/<(platform_name)/lib/opencv_highgui460.lib",
                                "<(ocrlitecnn_dir)/opencv-static/<(platform_name)/lib/opencv_imgcodecs460.lib",
                                "<(ocrlitecnn_dir)/opencv-static/<(platform_name)/lib/opencv_imgproc460.lib",
                                "<(ocrlitecnn_dir)/opencv-static/<(platform_name)/lib/opencv_photo460.lib",
                                "<(ocrlitecnn_dir)/opencv-static/<(platform_name)/lib/opencv_video460.lib",
                                "<(ocrlitecnn_dir)/opencv-static/<(platform_name)/lib/zlib.lib",
                                "<(ocrlitecnn_dir)/ocr-static/<(platform_name)/lib/OcrLiteNcnn.lib",
                                "<(ocrlitecnn_dir)/ncnn-static/<(platform_name)/lib/ncnn.lib"
                            ]
                        },
                        'msvs_settings': {
                            'VCCLCompilerTool': {
                                # 'WarningLevel': '3',
                                # 'DisableSpecificWarnings': ['4819'],
                                # 'WarnAsError': 'false',
                                # 'ExceptionHandling': '0',
                                'AdditionalOptions': [
                                    # '/EHsc',
                                    '/utf-8'
                                ]
                            }
                        },
                        'defines!': [
                            # '_USING_V110_SDK71_',
                            # '_HAS_EXCEPTIONS=0'
                        ],
                        'sources': [
                            #'src/win_delay_load_hook.cpp',
                            'src/framework.h',
                        ],
                        'include_dirs': [
                            "<(ocrlitecnn_dir)/opencv-static/<(platform_name)/include",
                            "<(ocrlitecnn_dir)/ncnn-static/<(platform_name)/include",
                            "<(ocrlitecnn_dir)/ocr-static/<(platform_name)/include"
                        ],
                        'configurations': {
                            'Release': {
                                'msvs_settings': {
                                    'VCCLCompilerTool': {
                                        # 多线程 MT (/MT)
                                        'RuntimeLibrary': '0',
                                        # 完全优化 /Os
                                        'Optimization': '2',
                                        # 使用内部函数 /Oi
                                        'EnableIntrinsicFunctions': 'true',
                                        # 程序数据库 (/Zi)
                                        'DebugInformationFormat': '3',
                                        'AdditionalOptions': []
                                    }
                                },
                            },
                            'Debug': {
                                'msvs_settings': {
                                    'VCCLCompilerTool': {
                                        'RuntimeLibrary': '3',
                                        # 'WarningLevel': '3',
                                        # 'DisableSpecificWarnings': ['4819'],
                                        # 'WarnAsError': 'false',
                                        # 'ExceptionHandling': '0',
                                        'AdditionalOptions': []
                                    }
                                },
                            }
                        }
                    }
                ],
                [
                    'OS=="mac"',
                    {
                        'defines': [
                            '__MAC__'
                        ],
                        'link_settings': {
                            'libraries': [
                                "<(ocrlitecnn_dir)/ocr-static/<(platform_name)/lib/libOcrLiteNcnn.a",
                                "<(ocrlitecnn_dir)/ncnn-static/<(platform_name)/lib/libncnn.a",
                                "<(ocrlitecnn_dir)/opencv-static/<(platform_name)/lib/libIlmImf.a",
                                "<(ocrlitecnn_dir)/opencv-static/<(platform_name)/lib/liblibjpeg-turbo.a",
                                "<(ocrlitecnn_dir)/opencv-static/<(platform_name)/lib/liblibopenjp2.a",
                                "<(ocrlitecnn_dir)/opencv-static/<(platform_name)/lib/liblibpng.a",
                                "<(ocrlitecnn_dir)/opencv-static/<(platform_name)/lib/liblibtiff.a",
                                "<(ocrlitecnn_dir)/opencv-static/<(platform_name)/lib/liblibwebp.a",
                                "<(ocrlitecnn_dir)/opencv-static/<(platform_name)/lib/libopencv_core.a",
                                "<(ocrlitecnn_dir)/opencv-static/<(platform_name)/lib/libopencv_features2d.a",
                                "<(ocrlitecnn_dir)/opencv-static/<(platform_name)/lib/libopencv_flann.a",
                                "<(ocrlitecnn_dir)/opencv-static/<(platform_name)/lib/libopencv_highgui.a",
                                "<(ocrlitecnn_dir)/opencv-static/<(platform_name)/lib/libopencv_imgcodecs.a",
                                "<(ocrlitecnn_dir)/opencv-static/<(platform_name)/lib/libopencv_imgproc.a",
                                "<(ocrlitecnn_dir)/opencv-static/<(platform_name)/lib/libopencv_photo.a",
                                "<(ocrlitecnn_dir)/opencv-static/<(platform_name)/lib/libopencv_video.a",
                                "<(ocrlitecnn_dir)/opencv-static/<(platform_name)/lib/libzlib.a"
                            ]
                        },
                        'defines!': [
                            # '_NOEXCEPT',
                            '-std=c++11'
                        ],
                        'sources': [
                            # 'utils.mm'
                        ],
                        'include_dirs': [
                            "<(ocrlitecnn_dir)/opencv-static/<(platform_name)/include",
                            "<(ocrlitecnn_dir)/ncnn-static/<(platform_name)/include",
                            "<(ocrlitecnn_dir)/ocr-static/<(platform_name)/include"
                        ],
                        'xcode_settings': {
                            # 'ALWAYS_SEARCH_USER_PATHS': 'NO',
                            #'i386', 'x86_64'
                            'conditions': [
                                ['target_arch=="x64"', {
                                    'ARCHS': ['x86_64']
                                }],
                                ['target_arch=="arm64"', {
                                    'ARCHS': ['arm64']
                                }]
                            ],
                            'MACOSX_DEPLOYMENT_TARGET': '10.14',
                            # 'CC': 'clang',
                            # 'GCC_VERSION': 'com.apple.compilers.llvm.clang.1_0',
                            # 'CLANG_CXX_LANGUAGE_STANDARD': 'c++0x',
                            # libstdc++, c++11, libc++
                            # 'CLANG_CXX_LIBRARY': 'libstdc++',
                            # 'GCC_ENABLE_OBJC_GC': 'unsupported',
                            'EXCUTABLE_EXTENSION': 'node',
                            'FRAMEWORK_SEARCH_PATHS': [
                                "<(ocrlitecnn_dir)/opencv-static/<(platform_name)/lib",
                                "<(ocrlitecnn_dir)/ncnn-static/<(platform_name)/lib",
                                "<(ocrlitecnn_dir)/ocr-static/<(platform_name)/lib"
                            ],
                            'GCC_ENABLE_CPP_EXCEPTIONS': 'YES',
                            # 'GCC_SYMBOLS_PRIVATE_EXTERN': 'NO',
                            'DEBUG_INFORMATION_FORMAT': 'dwarf-with-dsym',
                            # 'DEPLOYMENT_POSTPROCESSING': 'YES',
                            'OTHER_CFLAGS': [
                                # "-framework Foundation",
                                # "-framework CoreFoundation"
                                # '-fno-eliminate-unused-debug-symbols',
                                # '-mmacosx-version-min=10.8',
                                # compile use oc++
                                #'-x objective-c++',
                            ],
                            'OTHER_CPLUSPLUSFLAGS': [
					            "$(OTHER_CFLAGS)",
					            "-frtti",
                            ],
                            # 'WARNING_CFLAGS': ['-Wno-deprecated-declarations'],
                            # 'WARNING_CFLAGS!': ['-Wall', '-Wextra',],
                            # 'WARNING_CXXFLAGS': ['-Wstrict-aliasing', '-Wno-deprecated',],
                        }  # xcode_settings
                    }
                ]
            ]
        }
    ]
}
