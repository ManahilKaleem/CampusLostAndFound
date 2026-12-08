#!/bin/sh
set -eu
mkdir -p "${DATA_DIR:-/var/data}"
# Seed only missing files. Existing persistent records are never overwritten.
for file in items.json claims.json activity.json undo_history.json; do
  if [ ! -f "${DATA_DIR:-/var/data}/$file" ] && [ -f "/app/Backend/data/$file" ]; then
    cp "/app/Backend/data/$file" "${DATA_DIR:-/var/data}/$file"
  fi
done
exec /app/campus-lost-found-server
