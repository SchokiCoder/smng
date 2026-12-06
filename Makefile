# SPDX-License-Identifier: MPL-2.0
# Copyright (C) 2021 - 2023, 2026  Andy Frank Schoknecht

APP_VERSION !=git describe --abbrev=0 --tags

GIT_HEAD !=git rev-parse --short HEAD

APP_NAME         :=smng
APP_NAME_FORMAL  :=SchokiManager
APP_LICENSE      :=MPL-2.0
APP_LICENSE_URL  :=https://mozilla.org/MPL/2.0
APP_REPOSITORY   :=https://github.com/SchokiCoder/smng

C_FLAGS       :=-std=c89 -pedantic -Wall -Wextra -Wvla -Wno-unused-variable -Wimplicit-fallthrough
C_FLAGS_DEBUG :=$(C_FLAGS) -fsanitize=address,undefined -g

C_DEFINES :=-D APP_NAME='"$(APP_NAME)"' -D APP_NAME_FORMAL='"$(APP_NAME_FORMAL)"' -D APP_LICENSE='"$(APP_LICENSE)"' -D APP_LICENSE_URL='"$(APP_LICENSE_URL)"' -D APP_REPOSITORY='"$(APP_REPOSITORY)"' -D APP_VERSION='"$(APP_VERSION)"'

GO_DEFINES :=-ldflags "-X 'main.AppName=$(APP_NAME)' -X 'main.AppNameFormal=$(APP_NAME_FORMAL)' -X 'main.AppLicense=$(APP_LICENSE)' -X 'main.AppLicenseUrl=$(APP_LICENSE_URL)' -X 'main.AppRepository=$(APP_REPOSITORY)' -X 'main.AppVersion=$(APP_VERSION)'"

.PHONY: all clean run test vet

all: $(APP_NAME)

clean:
	rm -f $(APP_NAME)

run: clean $(APP_NAME) vet
	./$(APP_NAME)

vet:
	go vet

test: SDB_test
	./$<

$(APP_NAME): main.go Makefile
	go build $(GO_DEFINES) -o $@

SDB_test: SDB_test.c SDB.h Makefile
	cc $(C_FLAGS_DEBUG) $(C_DEFINES) -o $@ $<
