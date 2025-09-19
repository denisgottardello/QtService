@echo off

rem
rem If the service has a dipendence
rem please fill the depend string.
rem Example:
rem depend= "Tcpip\EventLog\PostgreSQL" ^
rem

for %%F in ("QtServiceTest.exe") do (
	sc create "QtService Test" ^
		binpath= "%%~fF" ^
		depend= "" ^
		start= auto
	sc description "QtService Test" "Qt5 and Qt6 Windows and Linux service example"
	sc failure "QtService Test" reset= 60 actions= restart/5000
)
