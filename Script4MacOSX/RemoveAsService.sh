#!/bin/sh

echo "Stopping QtServiceTest daemon..."
launchctl stop QtServiceTest

echo "Removing QtServiceTest daemon..."
launchctl unload /Library/LaunchDaemons/QtServiceTest.plist
