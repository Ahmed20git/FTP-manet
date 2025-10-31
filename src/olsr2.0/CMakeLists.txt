build_lib(
  LIBNAME olsr2.0
  SOURCE_FILES
    helper/olsr2_0-helper.cc
    model/olsr2.0-header.cc
    model/olsr2.0-routing-protocol.cc
    model/olsr2.0-state.cc
  HEADER_FILES
    helper/olsr2_0-helper.h
    model/olsr2.0-header.h
    model/olsr2.0-repositories.h
    model/olsr2.0-routing-protocol.h
    model/olsr2.0-state.h
  LIBRARIES_TO_LINK ${libinternet}
  TEST_SOURCES
    test/regression-test-suite.cc
    test/bug780-test.cc
    test/hello-regression-test.cc
    test/olsr-header-test-suite.cc
    test/olsr-routing-protocol-test-suite.cc
    test/tc-regression-test.cc
)
