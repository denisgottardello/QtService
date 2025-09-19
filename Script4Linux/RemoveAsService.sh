#!/bin/sh

echo "Stopping QtServiceTest daemon..."
systemctl stop QtServiceTest.service

echo "Removing QtServiceTest daemon..."
systemctl disable QtServiceTest.service
systemctl daemon-reload
