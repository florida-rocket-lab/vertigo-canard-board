Import("env")

env.BuildSources("$BUILD_DIR/native_mocks", "$PROJECT_DIR/test/native/mocks")
env.BuildSources("$BUILD_DIR/native_common", "$PROJECT_DIR/test/native/common")