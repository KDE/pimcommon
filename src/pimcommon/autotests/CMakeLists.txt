# SPDX-License-Identifier: CC0-1.0
# SPDX-FileCopyrightText: none

if(ENABLE_PCH)
    # No Qt::Test: its QT_TESTCASE_BUILDDIR differs in each directory and the PCH would be refused
    file(CONFIGURE OUTPUT pimcommontestspch.cpp CONTENT "")
    add_library(pimcommontestspch STATIC ${CMAKE_CURRENT_BINARY_DIR}/pimcommontestspch.cpp)
    set_target_properties(
        pimcommontestspch
        PROPERTIES
            AUTOMOC
                OFF
            AUTOUIC
                OFF
            POSITION_INDEPENDENT_CODE
                OFF
    )
    target_compile_definitions(pimcommontestspch PRIVATE QT_FORCE_ASSERTS)
    target_link_libraries(pimcommontestspch KPim6::PimCommon)
    target_precompile_headers(
        pimcommontestspch
        PRIVATE
            <QAbstractItemModel>
            <QDateTime>
            <QUrl>
            <QWidget>
    )
endif()

macro(add_pimcommon_regularexpression_unittest _source)
    get_filename_component(_name ${_source} NAME_WE)
    ecm_add_test(${_source} ${_name}.h
        TEST_NAME ${_name}
        NAME_PREFIX "pimcommon-regularexpression-"
        LINK_LIBRARIES Qt::Test Qt::Gui KPim6::PimCommon
    )
    if(ENABLE_PCH)
        target_precompile_headers(${_name} REUSE_FROM pimcommontestspch)
    endif()
endmacro()

add_pimcommon_regularexpression_unittest(regularexpressiontests.cpp)
add_pimcommon_regularexpression_unittest(pimutilstest.cpp)
