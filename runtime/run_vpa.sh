until video_processing_app; do
  exit_code=$?;
  if [[ $exit_code != 1 ]]; then
    echo "Video processing app stopped with exit code $exit_code. Restarting container"
    break
  fi
  echo "Video processing app stopped with exit code $exit_code.  Respawning.." >&2
  sleep 1
done