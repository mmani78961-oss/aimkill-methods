# To AIDE Users: If you are using 32-bit/ARMv7 phone, please remove arm64-v8a
APP_ABI := armeabi-v7a

# Use C++11 features like std::unordered_map
APP_STL := c++_static
APP_CPPFLAGS += -std=c++11

# Enable release optimizations and PIE
APP_OPTIM := release
APP_THIN_ARCHIVE := true
APP_PIE := true
