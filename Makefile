# SPDX-License-Identifier: MPL-2.0
# Copyright (C) 2021 - 2023, 2026  Andy Frank Schoknecht

APP_VERSION !=git describe --abbrev=0 --tags

GIT_HEAD !=git rev-parse --short HEAD

APP_NAME         :=smng
APP_NAME_FORMAL  :=SchokiManager
APP_LICENSE      :=MPL-2.0
APP_LICENSE_URL  :=https://mozilla.org/MPL/2.0
APP_REPOSITORY   :=https://github.com/SchokiCoder/smng

GO_DEFINES :=-ldflags "-X 'main.AppName=$(APP_NAME)' -X 'main.AppNameFormal=$(APP_NAME_FORMAL)' -X 'main.AppLicense=$(APP_LICENSE)' -X 'main.AppLicenseUrl=$(APP_LICENSE_URL)' -X 'main.AppRepository=$(APP_REPOSITORY)' -X 'main.AppVersion=$(APP_VERSION)'"

.PHONY: all clean

all: $(APP_NAME)

clean:
	rm -f $(APP_NAME)

run: clean $(APP_NAME) vet
	./$(APP_NAME)

vet:
	go vet

$(APP_NAME): Makefile main.go
	go build $(GO_DEFINES) -o $@
