# Copyright 2026 Choe Hwanjin
#
# This program is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 2 of the License, or
# (at your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program.  If not, see <https://www.gnu.org/licenses/>.

cmake_minimum_required(VERSION 3.13)

project(scim-hangul
    VERSION 0.4.0
    HOMEPAGE_URL "https://github.com/libhangul/scim-hangul"
    LANGUAGES CXX
)

option(ENABLE_NLS "Enable Native Language Support (gettext)" ON)

set(GETTEXT_PACKAGE "${PROJECT_NAME}")

include(GNUInstallDirs)

if(ENABLE_NLS)
    find_package(Gettext REQUIRED)
else()
    find_package(Gettext QUIET)
endif()

find_package(PkgConfig REQUIRED)

pkg_check_modules(SCIM REQUIRED IMPORTED_TARGET scim>=1.5.0)
pkg_get_variable(SCIM_ICONDIR scim icondir)
pkg_get_variable(SCIM_MODULEDIR scim moduledir)
pkg_get_variable(SCIM_DATADIR scim scimdatadir)

pkg_check_modules(SCIM_GTKUTILS IMPORTED_TARGET scim-gtkutils>=1.5.0)

pkg_check_modules(GTK REQUIRED IMPORTED_TARGET gtk4)

pkg_check_modules(LIBHANGUL REQUIRED IMPORTED_TARGET libhangul>=0.0.12)
pkg_get_variable(LIBHANGUL_PREFIX libhangul prefix)

set(SCIM_HANGUL_DATADIR "${SCIM_DATADIR}/hangul")

add_subdirectory(src)
add_subdirectory(data)
add_subdirectory(po)

message(STATUS "CMAKE_INSTALL_PREFIX:   ${CMAKE_INSTALL_PREFIX}")
message(STATUS "ENABLE_NLS:             ${ENABLE_NLS}")
message(STATUS "SCIM_VERSION:           ${SCIM_VERSION}")
message(STATUS "SCIM_ICONDIR:           ${SCIM_ICONDIR}")
message(STATUS "SCIM_MODULEDIR:         ${SCIM_MODULEDIR}")
message(STATUS "SCIM_DATADIR:           ${SCIM_DATADIR}")
message(STATUS "SCIM_HANGUL_DATADIR:    ${SCIM_HANGUL_DATADIR}")
message(STATUS "SCIM_GTKUTILS_VERSION:  ${SCIM_GTKUTILS_VERSION}")
message(STATUS "GTK_VERSION:            ${GTK_VERSION}")
message(STATUS "LIBHANGUL_PREFIX:       ${LIBHANGUL_PREFIX}")
message(STATUS "LIBHANGUL_VERSION:      ${LIBHANGUL_VERSION}")
