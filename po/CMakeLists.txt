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

file(READ "${CMAKE_CURRENT_SOURCE_DIR}/LINGUAS" LINGUAS)
string(STRIP "${LINGUAS}" LINGUAS)
separate_arguments(LINGUAS UNIX_COMMAND "${LINGUAS}")
list(TRANSFORM LINGUAS APPEND ".po" OUTPUT_VARIABLE POFILES)

set(POTFILE "${CMAKE_CURRENT_SOURCE_DIR}/${GETTEXT_PACKAGE}.pot")

if(ENABLE_NLS)
    gettext_create_translations("${POTFILE}" ALL ${POFILES})
endif()

find_program(XGETTEXT_EXECUTABLE xgettext)
if(NOT XGETTEXT_EXECUTABLE)
    set(XGETTEXT_EXECUTABLE xgettext)
endif()

add_custom_target(update-pot
    COMMAND "${XGETTEXT_EXECUTABLE}"
        --default-domain=${GETTEXT_PACKAGE}
        --keyword=_
        --keyword=N_
        --from-code=UTF-8
        --files-from="${CMAKE_CURRENT_SOURCE_DIR}/POTFILES.in"
        --package-name="${PROJECT_NAME}"
        --package-version="${PROJECT_VERSION}"
        --msgid-bugs-address="${PROJECT_HOMEPAGE_URL}"
        --output="${CMAKE_CURRENT_SOURCE_DIR}/${GETTEXT_PACKAGE}.pot"
    WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
    COMMENT "Extracting ${GETTEXT_PACKAGE}.pot"
)
