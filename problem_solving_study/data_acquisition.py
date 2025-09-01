import tkinter as tk
from tkinter import messagebox
from datetime import datetime
import serial
import threading

class DataAcquisitionGUI:
    def __init__(self, root):
        self.root = root
        self.root.title("Data Acquisition Control")
        self.root.geometry("400x300")

        # Initialize variables
        self.serial_port = None
        self.is_acquiring = False
        self.data_buffer = []
        self.file = None
        self.timer_thread = None

        # GUI components
        self.status_label = tk.Label(root, text="Status: Ready", font=("Helvetica", 12))
        self.status_label.pack(pady=20)

        self.start_button = tk.Button(root, text="Start", font=("Helvetica", 12), command=self.start_acquisition)
        self.start_button.pack(pady=10)

        self.stop_button = tk.Button(root, text="Stop", font=("Helvetica", 12), command=self.stop_acquisition)
        self.stop_button.pack(pady=10)

        # Attempt to connect to the serial port
        try:
            self.serial_port = serial.Serial('COM5', 128000, timeout=1)  # Replace 'COM5' with the actual port
            print("Serial connection established.")
        except Exception as e:
            messagebox.showerror("Error", f"Serial connection error: {e}")
            print("Serial connection failed.")

    def start_acquisition(self):
        if not self.is_acquiring:
            self.is_acquiring = True
            self.status_label.config(text="Status: Acquiring")
            print("Data acquisition started.")

            # Open file for saving data
            self.file = open('Maiolica.txt', 'w')

            # Start acquisition in a separate thread
            self.timer_thread = threading.Thread(target=self.read_serial_data)
            self.timer_thread.daemon = True
            self.timer_thread.start()
        else:
            print("Already acquiring data.")

    def stop_acquisition(self):
        if self.is_acquiring:
            self.is_acquiring = False
            self.status_label.config(text="Status: Stopped")
            print("Data acquisition stopped.")

            # Write remaining buffer to file
            if self.data_buffer:
                self.file.write("\n".join(self.data_buffer) + "\n")
                self.data_buffer = []

            # Close the file
            if self.file:
                self.file.close()
                print("Data saved.")
        else:
            print("Data acquisition is not running.")

    def read_serial_data(self):
        try:
            while self.is_acquiring:
                if self.serial_port.in_waiting > 0:
                    serial_line = self.serial_port.readline().decode('utf-8').strip()
                    current_time = datetime.now().strftime("%Y-%m-%d %H:%M:%S.%f")[:-3]
                    #timestamped_line = f"{current_time}, {serial_line}"
                    timestamped_line = f"{serial_line}"

                    # Append to buffer
                    self.data_buffer.append(timestamped_line)

                    # Write to file in batches of 100 lines
                    if len(self.data_buffer) >= 100:
                        self.file.write("\n".join(self.data_buffer) + "\n")
                        self.data_buffer = []
        except Exception as e:
            print(f"Error during data reading: {e}")
            self.stop_acquisition()

if __name__ == "__main__":
    root = tk.Tk()
    app = DataAcquisitionGUI(root)
    root.mainloop()
