#!/bin/bash
# install_pkg.sh <package folder BSP64> <build name> "<note>" : wrapper. The work is done by bspx (C:\BSP\BSP_Source\tools\bspx, bspx\install.py); same arguments, same logs.
# The ONLY install path (lane D 17/12): the old installers (install_pkg.py, install_pkg_old*.sh, tools\scripts\install_*.ps1) are in MOD\_retired\install_scripts_20261217 (RETIRED.log).
# Dry run: install_pkg.sh --dry-run FOLDER NAME "NOTE". Exit 0 = installed, anything else = nothing changed (3 = refused: game running or unsure).
exec py -3 -B "C:/BSP/BSP_Source/tools/bspx/bspx.py" install "$@"
