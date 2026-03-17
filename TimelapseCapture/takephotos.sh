## This script schedules and captures time-lapse images from a USB camera on a Mac (Terminal).
# run: bash takephotos.sh $1 $2
# $1 = total duration to capture images (e.g., 1s, 1m, 1h)
# $2 = interval between images in seconds
# example: bash takephotos.sh 4h 1
# Note: the scheduled start time of photo collection can be set too (see below). 

# Prevent the computer from sleeping while the script runs
caffeinate -i -w $$ &

# Get current time (epoch seconds)
current_epoch=$(gdate +%s)

# Set the scheduled start time (if you want it to start immediately, set for any time in the past)
target_epoch=$(gdate -d '11/29/2021 14:30' +%s)

# Calculate how many seconds to wait until the start time
sleep_seconds=$(( target_epoch - current_epoch ))

# Wait until the scheduled start time
sleep $sleep_seconds

echo "Starting image capture..."

# Capture images using the USB camera for the specified duration and interval. 
# Be sure to change the camera name from "USB Camera" to your camera name
gtimeout "$1" imagesnap -t "$2" -d USB Camera --kill-after=1s