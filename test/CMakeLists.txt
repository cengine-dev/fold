# Configuracao dos testes (mesmo padrao dos irmaos e da cengine)

include(FetchContent)

FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.17.0
)

FetchContent_MakeAvailable(googletest)

add_executable(fold_tests
    "${CMAKE_CURRENT_SOURCE_DIR}/fold/domain/DogTest.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/fold/domain/ContactTest.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/fold/domain/SeparationTest.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/fold/domain/SheepSightTest.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/fold/domain/WolfBrainTest.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/fold/domain/FieldTest.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/fold/domain/PenTest.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/fold/domain/SheepBrainTest.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/fold/domain/GrazeTest.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/fold/domain/PastureTest.cpp"
)

target_link_libraries(fold_tests
  PRIVATE
  fold_domain
  gtest_main
)

include(GoogleTest)

gtest_discover_tests(fold_tests)
