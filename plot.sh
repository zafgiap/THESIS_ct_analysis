#!/usr/bin/env bash
# 
# Checks if a virtual environment named .TH_venv exists, if not creates it
# and installs the requirements of the project from requirements.txt
# Runs the plot_ttests.py that plots everything the TH_results/ folder has, together
#
# Overwrites identically named plots!
#
# Usage:
#   ./plot.sh                 # asks for the plot name
#   ./plot.sh my_plot         # saves TH_plot/my_plot.png, title "my_plot"
#   ./plot.sh my_plot --logy  # same, with a log y-axis

set -euo pipefail

cd "$(dirname "$0")"

VENV=.TH_venv

if [ ! -d "$VENV" ]; then
    echo "Creating virtual environment in $VENV ..."
    python3 -m venv "$VENV"
    "$VENV/bin/pip" install --quiet --upgrade pip
fi

source "$VENV/bin/activate"

if ! python -c "import matplotlib" 2>/dev/null; then
    echo "Installing requirements into $VENV ..."
    pip install --quiet -r requirements.txt
fi

if [ $# -eq 0 ]; then
    read -r -p "Plot name: " name
    set -- "$name"
fi

python plot_ttests.py "$@"
