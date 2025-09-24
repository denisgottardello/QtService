#!/bin/sh

echo "Creating QtServiceTest daemon..."
#launchctl bootstrap gui/$(id -u) /Library/LaunchDaemons/QtService.plist
launchctl bootstrap system /Library/LaunchDaemons/QtService.plist
