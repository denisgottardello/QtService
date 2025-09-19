#!/bin/sh

echo "Creating QtServiceTest daemon..."
systemctl enable QtServiceTest.service
systemctl daemon-reload
