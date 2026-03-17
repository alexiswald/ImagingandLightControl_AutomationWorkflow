import serial
import time
import datetime

# Function to calculate target datetime
def calculate_target(hour, minute):
    now = datetime.datetime.now()
    return datetime.datetime(now.year, now.month, now.day, hour, minute, 0)

# Function to check if the current date is before or on the specified date
def is_past_or_today(target_date):
    return datetime.datetime.now() <= target_date

if __name__ == '__main__':
    # Set up serial connection to Arduino (change port as needed)
    ser = serial.Serial('/dev/cu.usbmodem14701', 9600, timeout=1)
    ser.flush()

    # Define the scheduled actions (hours and minutes for each command)
    actions = [
        (09, 00, "startdawn"),   # Ex: start dawn sequence at 9 AM
        (21, 00, "startdusk")    # Ex: start dusk sequence at 9 PM
    ]

    while True:
        now = datetime.datetime.now()
       
        # Loop over each action
        for hour, minute, command in actions:
            # Calculate target datetime for the action
            target = calculate_target(hour, minute)

            # Check if the action should be performed today
            if is_past_or_today(target):
                delta = target - datetime.datetime.now()
                if delta > datetime.timedelta(0):
                    time.sleep(delta.total_seconds())  # Wait until the target time
                    ser.write((command + "\n").encode())  # Send command to Arduino
                    print(f"Sent command: {command}")

        # Sleep until the start of the next day
        now = datetime.datetime.now()
        next_day = datetime.datetime(now.year, now.month, now.day) + datetime.timedelta(days=1)
        time_to_next_day = (next_day - now).total_seconds()
        time.sleep(time_to_next_day)
