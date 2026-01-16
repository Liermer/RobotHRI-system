echo "[1/2] Run preflight (run.sh)..."
RUNSH="run.sh"
if [[ ! -x "$RUNSH" ]]; then
  echo "[ERR] $RUNSH not found or not executable."
  echo "      Try: chmod +x $RUNSH"
  exit 1
fi

# Always run run.sh with sudo (required)
sudo -E "$RUNSH"

echo "[2/2] Run robotHRI..."
BIN="./build/robotHRI"
if [[ ! -x "$BIN" ]]; then
  echo "[ERR] Executable not found or not executable: $BIN"
  echo "      Check build output and target name."
  exit 1
fi

# Default to sudo for EtherCAT/raw socket. Allow opt-out with USE_SUDO=0
if [[ "${USE_SUDO:-1}" == "1" ]]; then
  exec sudo -E "$BIN"
else
  exec "$BIN"
fi
