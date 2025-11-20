# CMake generated Testfile for 
# Source directory: /Users/henriqueforlanimasini/Projects/kvstore
# Build directory: /Users/henriqueforlanimasini/Projects/kvstore/build
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test([=[KVStoreTests]=] "/Users/henriqueforlanimasini/Projects/kvstore/build/kvstore_tests")
set_tests_properties([=[KVStoreTests]=] PROPERTIES  _BACKTRACE_TRIPLES "/Users/henriqueforlanimasini/Projects/kvstore/CMakeLists.txt;47;add_test;/Users/henriqueforlanimasini/Projects/kvstore/CMakeLists.txt;0;")
subdirs("_deps/googletest-build")
