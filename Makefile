#	SchokiManager
#	Copyright (C) 2021, 2026  Andy Frank Schoknecht
#
#	This program is free software: you can redistribute it and/or modify
#	it under the terms of the GNU General Public License as published by
#	the Free Software Foundation, either version 3 of the License, or
#	(at your option) any later version.
#
#	This program is distributed in the hope that it will be useful,
#	but WITHOUT ANY WARRANTY; without even the implied warranty of
#	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
#	GNU General Public License for more details.
#
#	You should have received a copy of the GNU General Public License
#	along with this program.  If not, see <https://www.gnu.org/licenses/>.

APP_NAME        :=smng
APP_VERSION     !=git describe --abbrev=0 --tags
APP_LICENSE     :=GPL-3.0-or-later
APP_LICENSE_URL :=https://www.gnu.org/licenses/
APP_REPOSITORY  :=https://github.com/SchokiCoder/smng

CC      :=cc
CFLAGS  :=-std=c99 -Wall -Wextra
DEFINES :=-D APP_NAME='"$(APP_NAME)"' -D APP_LICENSE='"$(APP_LICENSE)"' -D APP_LICENSE_URL='"$(APP_LICENSE_URL)"' -D APP_REPOSITORY='"$(APP_REPOSITORY)"' -D APP_VERSION='"$(APP_VERSION)"'
LIBS    !=pkg-config --cflags --libs sqlite3

#INSTALL_BIN_DIR = /usr/bin
INSTALL_BIN_DIR = ~/.local/bin

.PHONY: all clean install uninstall

all: $(APP_NAME)

clean:
	rm -f $(APP_NAME) *.o

install:
	mkdir -p $(INSTALL_BIN_DIR)
	cp -f $(APP_NAME) $(INSTALL_BIN_DIR)
	chmod 755 $(INSTALL_BIN_DIR)/$(APP_NAME)

uninstall:
	rm -f $(INSTALL_BIN_DIR)/$(APP_NAME)

$(APP_NAME): src/* Makefile
	$(CC) $(CFLAGS) $(DEFINES) -o $@ src/*.c $(LIBS)
