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

install(
    FILES
        scim-hangul.png
        scim-hangul-on.png
        scim-hangul-off.png
    DESTINATION
        ${SCIM_ICONDIR}
)

install(
    FILES
        symbol.txt
    DESTINATION
        ${SCIM_HANGUL_DATADIR}
)
