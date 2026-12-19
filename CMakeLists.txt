
cmake_minimum_required(VERSION 3.21)

project(CashManager2 VERSION 2.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

qt_add_executable(CashManager2
        main.cpp
        MainWindow.cpp
        MainWindow.h
        Transaction.h
        TransactionStorage.cpp
        TransactionStorage.h
        TransactionDialog.cpp
        TransactionDialog.h
        ui/mainwindow.ui
        ui/TransactionDialog.ui
        GradientBackground.cpp
        GradientBackground.h
        InstallmentPlan.cpp
        InstallmentPlan.h
        PaymentFrequency.cpp
        PaymentFrequency.h
)

set_target_properties(CashManager2 PROPERTIES
        AUTOUIC_SEARCH_PATHS "${CMAKE_CURRENT_SOURCE_DIR}/ui"
)

target_link_libraries(CashManager2 PRIVATE Qt6::Widgets)
