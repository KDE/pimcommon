# SPDX-License-Identifier: CC0-1.0
# SPDX-FileCopyrightText: none

if(ENABLE_PCH)
    # No Qt::Test: its QT_TESTCASE_BUILDDIR differs in each directory and the PCH would be refused
    file(CONFIGURE OUTPUT pimcommonakonaditestspch.cpp CONTENT "")
    add_library(pimcommonakonaditestspch STATIC ${CMAKE_CURRENT_BINARY_DIR}/pimcommonakonaditestspch.cpp)
    set_target_properties(
        pimcommonakonaditestspch
        PROPERTIES
            AUTOMOC
                OFF
            AUTOUIC
                OFF
            POSITION_INDEPENDENT_CODE
                OFF
    )
    target_compile_definitions(pimcommonakonaditestspch PRIVATE QT_FORCE_ASSERTS)
    target_link_libraries(
        pimcommonakonaditestspch
        KPim6::AkonadiCore
        KPim6::PimCommonAkonadi
    )
    target_precompile_headers(
        pimcommonakonaditestspch
        PRIVATE
            <QAbstractItemModel>
            <QDateTime>
            <QUrl>
            <QWidget>
    )
endif()

ecm_add_test(imapaclattributetest.cpp
    TEST_NAME imapaclattributetest
    NAME_PREFIX "pimcommon-acl-"
    LINK_LIBRARIES Qt::Test Qt::Gui KPim6::AkonadiCore KPim6::IMAP KPim6::PimCommonAkonadi
    GUI
)

ecm_add_test(collectionaclwidgettest.cpp ../collectionaclwidget.cpp
    TEST_NAME collectionaclwidgettest
    NAME_PREFIX "pimcommon-acl-"
    LINK_LIBRARIES Qt::Test Qt::Gui KPim6::AkonadiCore KPim6::IMAP KPim6::PimCommonAkonadi KF6::I18n
)

if(ENABLE_PCH)
    target_precompile_headers(imapaclattributetest REUSE_FROM pimcommonakonaditestspch)
    target_precompile_headers(collectionaclwidgettest REUSE_FROM pimcommonakonaditestspch)
endif()
