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

set(SCIM_HANGUL_DEFINITIONS
    ENABLE_NLS=$<BOOL:${ENABLE_NLS}>
    GETTEXT_PACKAGE="${GETTEXT_PACKAGE}"
    SCIM_ICONDIR="${SCIM_ICONDIR}"
    SCIM_HANGUL_DATADIR="${SCIM_HANGUL_DATADIR}"
    SCIM_HANGUL_ICON_FILE="${SCIM_ICONDIR}/scim-hangul.png"
    SCIM_HANGUL_LOCALEDIR="${CMAKE_INSTALL_FULL_LOCALEDIR}"
)

add_library(scim_hangul_imengine MODULE
    scim_hangul_imengine.cpp
    scim_hangul_imengine.h
)

set_target_properties(scim_hangul_imengine PROPERTIES
    OUTPUT_NAME hangul
    PREFIX ""
)

target_compile_definitions(scim_hangul_imengine
    PRIVATE
        ${SCIM_HANGUL_DEFINITIONS}
)

target_link_libraries(scim_hangul_imengine
    PRIVATE
        PkgConfig::SCIM
        PkgConfig::LIBHANGUL
)

install(
    TARGETS scim_hangul_imengine
    LIBRARY DESTINATION "${SCIM_MODULEDIR}/IMEngine"
)

if(SCIM_GTKUTILS_FOUND)
    add_library(scim_hangul_imengine_setup MODULE
        scim_hangul_imengine_setup.cpp
    )

    set_target_properties(scim_hangul_imengine_setup PROPERTIES
        OUTPUT_NAME hangul-imengine-setup
        PREFIX ""
    )

    target_compile_definitions(scim_hangul_imengine_setup
        PRIVATE
            ${SCIM_HANGUL_DEFINITIONS}
    )

    target_link_libraries(scim_hangul_imengine_setup
        PRIVATE
            PkgConfig::SCIM_GTKUTILS
            PkgConfig::GTK
            PkgConfig::LIBHANGUL
    )

    install(
        TARGETS scim_hangul_imengine_setup
        LIBRARY DESTINATION "${SCIM_MODULEDIR}/SetupUI"
    )
endif()
