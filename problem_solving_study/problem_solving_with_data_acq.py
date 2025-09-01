import tkinter as tk
from tkinter import messagebox
from datetime import datetime
import time
import threading
import serial

username = "JohnJaneDoe"  # Enter your username here

file1 = f"./answers/{username}_answers.tsv"
file2 = f"./sentences/{username}_sentences.tsv"
file3 = f"./activity/{username}_activity.txt"

class MathExperimentApp:
    def __init__(self, root):
        self.root = root
        self.root.title("Problem Solving Task")
        self.root.geometry("800x600")

        self.elapsed_time = 0
        self.question_index = 0
        self.start_time = None
        self.answers = []
        self.problem_solving_time = 180  # 3 minutes for problem-solving
        self.waiting = False
        self.post_problem_time = 120  # 2 minutes calm down phase
        self.post_problem_elapsed = 0  # Start counting from 0 seconds
        self.sentence_time_left = 60

        self.questions = [
            "Subtract: 26 - 8",
            "Multiply: 16 x 6",
            "Solve: {15 x 32 ÷ 2 x 5} ÷ 75",
            "Solve: 12 + 6 x 27 ÷ 3 + 2 - 16 ÷ 8 x 2",
            "Find mode of: 2, 6, 4, 5, 0, 2, 1, 3, 2, 3",
            "Multiply: (3x²)(-x²y)(-a²x)",
            "Find the zeroes of the quadratic polynomial: x² + 7x + 10.",
            "Let a, b and c be positive integers. If a + b=4, b + c=8 and c + a=6. What is the value of a x b x c?"
        ]

        self.sentences = [
            "A gentle breeze carried the scent of fresh rain through the quiet, dimly lit cobblestone streets.",
            "The old library, with its towering bookshelves and flickering candlelight, felt like a portal to another world.",
            "Waves crashed against the rocky shore, their rhythmic roar blending with the calls of distant seagulls.",
            "As the first raindrops touched the parched earth, the air filled with the rich, nostalgic scent of petrichor."
        ]

        self.data_acquisition = DataAcquisition()  # Initialize data acquisition
        self.create_gui()
        self.save_file = open(file1, "w")
        self.save_file.write("question\tanswer\tstart_time\tend_time\n")

        self.instructions_file = open(file2,"w")
        self.instructions_file.write("sentence\tstart_time\tend_time\n")

        self.timer_running = False
        self.problem_timer_running = False
        self.problem_time_left = self.problem_solving_time

    def create_gui(self):
        self.timer_label = tk.Label(self.root, text="00:00", font=("Helvetica", 16), anchor="center")
        self.timer_label.pack(pady=10)

        self.instructions_label = tk.Label(self.root, text="Welcome to the Experiment", font=("Helvetica", 18), anchor="center")
        self.instructions_label.pack(pady=20)

        self.answer_box = tk.Entry(self.root, font=("Helvetica", 14))
        self.answer_box.pack(pady=10)
        self.answer_box.config(state=tk.DISABLED)

        self.next_button = tk.Button(self.root, text="Next", command=self.next_question, state=tk.DISABLED)
        self.next_button.pack(pady=10)

        self.start_button = tk.Button(self.root, text="Start", command=self.start_experiment)
        self.start_button.pack(pady=20)

    def start_experiment(self):
        self.elapsed_time = 0
        self.start_button.config(state=tk.DISABLED)
        self.timer_running = True
        self.data_acquisition.start_acquisition()  # Start data acquisition
        threading.Thread(target=self.update_timer).start()
            
    def update_timer(self):
        self.elapsed_time = 0
        self.timer_running = True

        while self.timer_running:
            mins, secs = divmod(self.elapsed_time, 60)
            self.root.after(0, self.timer_label.config, {"text": f"{mins:02}:{secs:02}"})

            if self.elapsed_time <= 50:
                self.root.after(0, self.instructions_label.config, {"text": "Calm down and relax your mind!"})
            elif 50 < self.elapsed_time <= 60:
                countdown = 60 - self.elapsed_time
                self.root.after(0, self.instructions_label.config, {"text": f"Get ready to solve in: {countdown}s"})
            elif self.elapsed_time > 60 and self.question_index == 0:
                self.problem_timer_running = True
                self.root.after(0, self.start_questions)
                threading.Thread(target=self.problem_solving_timer, daemon=True).start()
                break  # Exit loop after starting questions

            self.elapsed_time += 1
            time.sleep(1)


    def problem_solving_timer(self):
        while self.problem_time_left > 0 and self.problem_timer_running:
            mins, secs = divmod(self.problem_time_left, 60)
            self.timer_label.config(text=f"Time left: {mins:02}:{secs:02}")
            self.problem_time_left -= 1
            time.sleep(1)

        self.problem_timer_running = False
        self.root.after(0, self.start_calm_down_phase)

    def start_questions(self):
        self.instructions_label.config(text=f"Q1: {self.questions[0]}")
        self.answer_box.config(state=tk.NORMAL)
        self.next_button.config(state=tk.NORMAL)
        self.start_time = datetime.now().strftime('%Y-%m-%d %H:%M:%S.%f')[:-3]

    def next_question(self):
        if self.question_index < len(self.questions):
            end_time = datetime.now().strftime('%Y-%m-%d %H:%M:%S.%f')[:-3]
            answer = self.answer_box.get()
            self.save_file.write(f"{self.question_index}\t{answer}\t{self.start_time}\t{end_time}\n")
            self.answers.append(answer)

            self.question_index += 1
            if self.question_index < len(self.questions):
                self.instructions_label.config(text=f"Q{self.question_index + 1}: {self.questions[self.question_index]}")
                self.answer_box.delete(0, tk.END)
                self.start_time = datetime.now().strftime('%Y-%m-%d %H:%M:%S.%f')[:-3]
            else:
                self.instructions_label.config(text="Wait till the timer completes before proceeding with the next step.")
                self.answer_box.config(state=tk.DISABLED)
                self.next_button.config(state=tk.DISABLED)
                self.waiting = True
                threading.Thread(target=self.wait_for_problem_timer).start()

    def wait_for_problem_timer(self):
        while self.problem_timer_running:
            time.sleep(1)
        self.root.after(0, self.start_calm_down_phase)

    def start_calm_down_phase(self):
        self.calm_down_timer()
    
    def calm_down_timer(self):
        if self.post_problem_elapsed < self.post_problem_time:
            mins, secs = divmod(self.post_problem_elapsed, 60)
            
            if 0 <= self.post_problem_elapsed <= 5:
                self.instructions_label.config(text="All questions completed. You did great!")
            elif 87 <= self.post_problem_elapsed <= 90:
                self.instructions_label.config(text="Take a deep breath in")
            elif 91 <= self.post_problem_elapsed <= 100:
                self.instructions_label.config(text="Hold your breath!")
            elif 101 <= self.post_problem_elapsed <= 104:
                self.instructions_label.config(text="Breathe out")
            else:
                self.instructions_label.config(text="Calm down and relax your mind!")

            self.timer_label.config(text=f"Elapsed time: {mins:02}:{secs:02}")

            # Cancel any previously scheduled calls to prevent multiple parallel executions
            if hasattr(self, 'calm_down_timer_id'):
                self.root.after_cancel(self.calm_down_timer_id)

            self.post_problem_elapsed += 1
            self.calm_down_timer_id = self.root.after(1000, self.calm_down_timer)  # Schedule next call
        else:
            self.root.after(0, self.start_sentence_phase)

    def start_sentence_phase(self):
        self.instructions_label.config(text="Read and write down the sentences in the paper provided.")
        self.sentence_index = 0
        threading.Thread(target=self.sentence_phase_timer).start()
        self.display_sentence()
   
    def sentence_phase_timer(self):
        if self.sentence_time_left > 0:
            mins, secs = divmod(self.sentence_time_left, 60)
            self.timer_label.config(text=f"Time left: {mins:02}:{secs:02}")

            # Cancel any previously scheduled calls to prevent multiple executions
            if hasattr(self, 'sentence_timer_id'):
                self.root.after_cancel(self.sentence_timer_id)

            self.sentence_time_left -= 1
            self.sentence_timer_id = self.root.after(1000, self.sentence_phase_timer)  # Schedule next call
        else:
            self.root.after(0, self.end_experiment)

    def display_sentence(self):
        if self.sentence_index < len(self.sentences):
            self.start_time = datetime.now().strftime('%Y-%m-%d %H:%M:%S.%f')[:-3]
            self.instructions_label.config(text=self.sentences[self.sentence_index])
            self.next_button.config(state=tk.NORMAL, command=self.next_sentence)
        else:
            self.instructions_label.config(text="Wait till the timer completes.")

    def next_sentence(self):
        end_time = datetime.now().strftime('%Y-%m-%d %H:%M:%S.%f')[:-3]

        if self.sentence_index < len(self.sentences):  # Ensure index is valid
            sentence = self.sentences[self.sentence_index]
            self.instructions_file.write(f"{self.sentence_index}\t{self.start_time}\t{end_time}\n")
            self.sentence_index += 1
            self.display_sentence()
        else:
            self.instructions_label.config(text="Wait till the timer completes.")
            self.next_button.config(state=tk.DISABLED)
            self.root.after(60000, self.end_experiment)  # Wait 1 min before ending

    def end_experiment(self):
        self.timer_running = False
        self.instructions_label.config(text="Experiment Completed! Thank you for your valuable time.")
        self.answer_box.config(state=tk.DISABLED)
        #self.next_button.config(state=tk.DISABLED)
        self.start_button.config(state=tk.NORMAL)
        self.save_file.close()
        self.instructions_file.close()
        self.data_acquisition.stop_acquisition()  # Stop data acquisition
        messagebox.showinfo("Experiment Complete", "Thank you for participating!")

class DataAcquisition:
    def __init__(self):
        self.serial_port = None
        self.is_acquiring = False
        self.data_buffer = []
        self.file = None
        self.timer_thread = None

        # Attempt to connect to the serial port
        try:
            self.serial_port = serial.Serial('COM5', 115200, timeout=1)  # Replace 'COM7' with the actual port
            print("Serial connection established.")
        except Exception as e:
            messagebox.showerror("Error", f"Serial connection error: {e}")
            print("Serial connection failed.")

    def start_acquisition(self):
        if not self.is_acquiring:
            self.is_acquiring = True
            print("Data acquisition started.")

            # Open file for saving data
            self.file = open(file3, 'w', encoding='utf-8')

            # Start acquisition in a separate thread
            self.timer_thread = threading.Thread(target=self.read_serial_data)
            self.timer_thread.daemon = True
            self.timer_thread.start()
        else:
            print("Already acquiring data.")

    def stop_acquisition(self):
        if self.is_acquiring:
            self.is_acquiring = False
            print("Data acquisition stopped.")

            # Join the thread to ensure it finishes before closing the file
            if self.timer_thread:
                self.timer_thread.join()

            # Write remaining buffer to file
            if self.data_buffer:
                try:
                    self.file.write("\n".join(self.data_buffer) + "\n")
                except UnicodeEncodeError as e:
                    print(f"Unicode encoding error while writing to file: {e}")
                self.data_buffer = []

            # Close the file
            if self.file:
                self.file.close()
                print("Data saved.")

    def read_serial_data(self):
        try:
            while self.is_acquiring:
                while self.serial_port and self.serial_port.in_waiting > 0:
                    serial_line = self.serial_port.readline().decode('utf-8', errors='replace').strip()
                    current_time = datetime.now().strftime("%Y-%m-%d %H:%M:%S.%f")[:-3]
                    timestamped_line = f"{current_time}, {serial_line}"
                    self.data_buffer.append(timestamped_line)

                # Write to file in batches of 100 lines
                if len(self.data_buffer) >= 100:
                    try:
                        cleaned_data = [line.encode('utf-8', errors='replace').decode('utf-8') for line in self.data_buffer]
                        self.file.write("\n".join(cleaned_data) + "\n")
                        self.data_buffer = []
                    except UnicodeEncodeError as e:
                        print(f"Unicode encoding error while writing to file: {e}")
        except Exception as e:
            print(f"Error during data reading: {e}")
            self.stop_acquisition()

if __name__ == "__main__":
    root = tk.Tk()
    app = MathExperimentApp(root)
    root.mainloop()