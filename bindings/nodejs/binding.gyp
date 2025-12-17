{
  "targets": [
    {
      "target_name": "rpi_rgb_led_matrix",
      "sources": [
        "src/addon.cpp",
        "src/rgb_matrix_wrapper.cpp",
        "src/canvas_wrapper.cpp",
        "src/options_wrapper.cpp",
        "src/runtime_options_wrapper.cpp",
        "src/matrix-stubs.cpp"
      ],
      "include_dirs": [
        "<!@(node -p \"require('node-addon-api').include\")",
        "include",
        "<(module_root_dir)/../../include"
      ],
      "includes": [
        "node_modules/node-addon-api/common.gypi"
      ],
      "cflags_cc": [
        "-fexceptions",
        "-std=c++17",
        "-O3",
        "-DNAPI_DISABLE_CPP_EXCEPTIONS",
        "-DNODE_ADDON_API_DISABLE_DEPRECATED"
      ],
      "cflags_cc!": [
        "-fno-exceptions"
      ],
      "defines": [
        "NAPI_DISABLE_CPP_EXCEPTIONS"
      ],
      "conditions": [
        ["OS=='darwin'", {
          "ldflags": [
            "-undefined",
            "dynamic_lookup"
          ]
        }],
        ["OS=='linux'", {
          "libraries": [
            "-L../../lib",
            "-lrgbmatrix",
            "-lrt",
            "-lm",
            "-lpthread"
          ],
          "cflags_cc": [
            "-fPIC"
          ],
          "ldflags": [
            "-Wl,-rpath,../../lib"
          ]
        }],
        ["OS=='win'", {
          "defines": ["_HAS_EXCEPTIONS=0"]
        }],
        ["OS=='linux'", {
          "cflags_cc": [
            "-fPIC"
          ],
          "ldflags": [
            "-Wl,-rpath,../../lib"
          ]
        }],
        ["target_arch=='arm'", {
          "cflags_cc": [
            "-march=armv7-a",
            "-mfpu=neon"
          ]
        }],
        ["target_arch=='arm64'", {
          "cflags_cc": [
            "-march=armv8-a"
          ]
        }]
      ],
      "xcode_settings": {
        "CLANG_CXX_LIBRARY": "libc++",
        "CLANG_CXX_LANGUAGE_STANDARD": "c++17",
        "GCC_ENABLE_CPP_EXCEPTIONS": "YES",
        "GCC_ENABLE_CPP_RTTI": "YES",
        "OTHER_CPLUSPLUSFLAGS": [
          "-DNAPI_DISABLE_CPP_EXCEPTIONS"
        ]
      },
      "msvs_settings": {
        "VCCLCompilerTool": {
          "ExceptionHandling": 1,
          "AdditionalOptions": ["/DNAPI_DISABLE_CPP_EXCEPTIONS"]
        }
      }
    }
  ]
}