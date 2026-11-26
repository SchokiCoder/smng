// SPDX-License-Identifier: MPL-2.0
// Copyright (C) 2021 - 2023, 2026  Andy Frank Schoknecht

package main

import (
	"fmt"
	"os"
)

var (
	AppLicense    string
	AppLicenseUrl string
	AppName       string
	AppNameFormal string
	AppRepository string
	AppVersion    string
)

const appAbout = `The source code of "%v" aka %v %v is available,
licensed under the %v at:
%v

If you did not receive a copy of the license, see below:
%v
`

func handleArgs (
) bool {
	for i := 1; i < len(os.Args); i++ {
		switch (os.Args[i]) {
		case "-a": fallthrough
		case "-about":
			fmt.Printf(
				appAbout,
				AppNameFormal,
				AppName,
				AppVersion,
				AppLicense,
				AppRepository,
				AppLicenseUrl)
			return false
		}
	}

	return true
}

func main (
) {
	if handleArgs() == false {
		return
	}

	fmt.Printf("YAY\n")
}
