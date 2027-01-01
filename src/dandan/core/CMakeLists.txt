add_library(DandanCore OBJECT)

target_sources(
  DandanCore
  PRIVATE CardData.cpp
          CardTypes.cpp
          CardDataFactory.cpp
          Library.cpp
          Battlefield.cpp
          EventManager.cpp
          Stack.cpp
          Game.cpp
          GameState.cpp
          Exile.cpp
          phases/BeginningPhase.cpp
          phases/MainPhase.cpp
          phases/EndingPhase.cpp
          phases/IPhase.cpp
          engine/ConditionManager.cpp
          engine/InputManager.cpp
          PreventionManager.cpp
          PlayerID.cpp
          ReplacementManager.cpp
          phases/CombatPhase.cpp
          Card.cpp
          actions/CardDrawAction.cpp
          actions/PlayCardAction.cpp
          Zone.cpp
          Player.cpp
          actions/ActivateAbilityAction.cpp
          actions/AttackAction.cpp
          actions/BlockAction.cpp
          CardID.cpp
          SBAManager.cpp
          PriorityManager.cpp
          Graveyard.cpp
          Hand.cpp
          Target.cpp
          TargetRequirement.cpp
          CardRegistry.cpp
          CastRequest.cpp
          CastContext.cpp
          actions/IAction.cpp
          CardCharacteristics.cpp)

target_sources(DandanCore PUBLIC FILE_SET HEADERS BASE_DIRS
  ${CMAKE_SOURCE_DIR}/include)

target_compile_features(DandanCore PRIVATE cxx_std_17)

if((CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
  OR(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC"))

  target_compile_options(DandanCore PRIVATE /W4)

elseif((CMAKE_CXX_COMPILER_ID STREQUAL "GNU") OR (CMAKE_CXX_COMPILER_ID MATCHES
                                                  "Clang"))

  target_compile_options(DandanCore PRIVATE -Wall -Wextra -Wpedantic)

endif()

target_include_directories(DandanCore PUBLIC ${CMAKE_SOURCE_DIR}/include)
target_include_directories(DandanCore PRIVATE ${CMAKE_SOURCE_DIR}/src)

if(DANDAN_ENABLE_LOGGING)
  target_link_libraries(DandanCore PRIVATE plog::plog)
endif()

if(DANDAN_BUILD_SERIALIZE)
  target_compile_definitions(DandanCore PRIVATE DANDAN_SERIALIZE)
  target_link_libraries(DandanCore PRIVATE nlohmann_json::nlohmann_json)
endif()

if(CODE_COVERAGE)
  target_code_coverage(DandanCore)
endif()
