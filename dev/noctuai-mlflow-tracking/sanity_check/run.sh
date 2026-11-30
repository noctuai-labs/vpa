# Log metrics, mimicing two separate python scripts
# (like train/ and eval/)
python log_metrics.py -b 64
python log_metrics.py -n eval -a 0.34

# Launch UI for manual preview, exit with CTRL+C
mlflow ui

# Clean up
rm -r mlruns/
