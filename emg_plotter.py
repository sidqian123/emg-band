#!/usr/bin/env python3
"""
ESP32 EMG Signal Plotter
Real-time visualization of EMG data from ESP32

Requirements:
    pip install pyserial matplotlib numpy scipy
"""

import serial
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation
from collections import deque
import numpy as np
from scipy import signal
import threading

class EMGPlotter:
    def __init__(self, port='COM3', baudrate=115200, max_points=500):
        """
        Initialize EMG plotter
        
        Args:
            port: Serial port (COM3 on Windows, /dev/ttyUSB0 on Linux, /dev/tty.* on Mac)
            baudrate: Serial baud rate (must match ESP32 code)
            max_points: Maximum data points to display
        """
        self.port = port
        self.baudrate = baudrate
        self.max_points = max_points
        
        # Data buffers
        self.time_data = deque(maxlen=max_points)
        self.raw_data = deque(maxlen=max_points)
        self.filtered_data = deque(maxlen=max_points)
        self.activity_data = deque(maxlen=max_points)
        
        # Serial connection
        self.ser = None
        self.running = False
        self.time_counter = 0
        
    def connect(self):
        """Connect to ESP32 via serial port"""
        try:
            self.ser = serial.Serial(self.port, self.baudrate, timeout=1)
            print(f"Connected to {self.port} at {self.baudrate} baud")
            self.running = True
            return True
        except Exception as e:
            print(f"Connection failed: {e}")
            return False
    
    def disconnect(self):
        """Disconnect from ESP32"""
        self.running = False
        if self.ser:
            self.ser.close()
            print("Disconnected from ESP32")
    
    def read_data(self):
        """Read data from serial port in background thread"""
        while self.running:
            try:
                if self.ser.in_waiting:
                    line = self.ser.readline().decode('utf-8').strip()
                    
                    # Skip header lines and empty lines
                    if line.startswith('Time') or not line or line.startswith('==='):
                        continue
                    
                    # Parse data line
                    try:
                        parts = line.split('\t')
                        if len(parts) >= 4:
                            time_ms = int(parts[0]) / 1000.0  # Convert to seconds
                            raw = int(parts[1])
                            filtered = float(parts[2])
                            activity = parts[4].strip() == "ACTIVE"
                            
                            self.time_data.append(time_ms)
                            self.raw_data.append(raw / 4095.0 * 3.3)  # Convert to voltage
                            self.filtered_data.append(filtered)
                            self.activity_data.append(1.0 if activity else 0.5)
                            
                    except (ValueError, IndexError):
                        pass
                        
            except Exception as e:
                print(f"Read error: {e}")
                continue
    
    def calculate_rms(self, data_list, window_size=20):
        """Calculate RMS value over window"""
        if len(data_list) < window_size:
            return 0
        window = list(data_list)[-window_size:]
        return np.sqrt(np.mean(np.array(window) ** 2))
    
    def plot(self):
        """Create and display real-time plot"""
        fig, axes = plt.subplots(3, 1, figsize=(12, 8))
        fig.suptitle('ESP32 EMG Signal - Real-time Monitor', fontsize=14, fontweight='bold')
        
        # Start data reading thread
        read_thread = threading.Thread(target=self.read_data, daemon=True)
        read_thread.start()
        
        def animate(frame):
            """Update plots"""
            if len(self.time_data) < 2:
                return
            
            time_array = np.array(list(self.time_data))
            raw_array = np.array(list(self.raw_data))
            filtered_array = np.array(list(self.filtered_data))
            
            # Clear previous plots
            for ax in axes:
                ax.clear()
            
            # Plot 1: Raw Signal
            axes[0].plot(time_array, raw_array, 'b-', linewidth=1, label='Raw Signal')
            axes[0].fill_between(time_array, raw_array, alpha=0.3)
            axes[0].set_ylabel('Voltage (V)', fontweight='bold')
            axes[0].set_title('Raw ADC Signal', fontweight='bold')
            axes[0].grid(True, alpha=0.3)
            axes[0].legend(loc='upper left')
            axes[0].set_ylim([0, 3.3])
            
            # Plot 2: Filtered Signal with Activity
            axes[1].plot(time_array, filtered_array, 'g-', linewidth=1.5, label='Filtered Signal')
            axes[1].fill_between(time_array, filtered_array, alpha=0.3, color='green')
            
            # Highlight active regions
            for i, activity in enumerate(self.activity_data):
                if activity > 0.7:  # ACTIVE
                    axes[1].axvspan(time_array[max(0, i-1)], time_array[i], 
                                   alpha=0.2, color='red')
            
            axes[1].set_ylabel('Voltage (V)', fontweight='bold')
            axes[1].set_title('Filtered Signal (Active regions in red)', fontweight='bold')
            axes[1].grid(True, alpha=0.3)
            axes[1].legend(loc='upper left')
            axes[1].set_ylim([-1, 3.3])
            
            # Plot 3: Activity Status and RMS
            rms_value = self.calculate_rms(filtered_array)
            
            activity_array = np.array(list(self.activity_data))
            axes[2].plot(time_array, activity_array, 'r-', linewidth=2, label='Activity Status')
            axes[2].fill_between(time_array, activity_array, alpha=0.3, color='red')
            axes[2].axhline(y=0.75, color='k', linestyle='--', alpha=0.5, label='Threshold')
            
            axes[2].set_xlabel('Time (s)', fontweight='bold')
            axes[2].set_ylabel('Status', fontweight='bold')
            axes[2].set_title(f'Muscle Activity | RMS: {rms_value:.3f}V', fontweight='bold')
            axes[2].set_ylim([0.4, 1.1])
            axes[2].set_yticks([0.5, 1.0])
            axes[2].set_yticklabels(['Rest', 'Active'])
            axes[2].grid(True, alpha=0.3)
            axes[2].legend(loc='upper left')
            
            # Update time axis
            if len(time_array) > 0:
                x_max = time_array[-1]
                for ax in axes:
                    ax.set_xlim([max(0, x_max - 10), x_max + 1])
        
        # Create animation
        ani = FuncAnimation(fig, animate, interval=100, blit=False)
        
        plt.tight_layout()
        plt.show()
        
        self.disconnect()

def main():
    """Main function"""
    print("ESP32 EMG Signal Plotter")
    print("========================\n")
    
    # Find COM port
    port = input("Enter COM port (default: COM3): ").strip() or "COM3"
    
    # On Mac, might be /dev/tty.usbserial-* or /dev/cu.usbserial-*
    # On Linux, might be /dev/ttyUSB0
    
    print(f"\nConnecting to {port}...")
    
    plotter = EMGPlotter(port=port, baudrate=115200)
    
    if plotter.connect():
        print("\nStarting real-time plot...")
        print("Close the plot window to exit.\n")
        plotter.plot()
    else:
        print("Failed to connect. Check:")
        print("  - COM port is correct")
        print("  - ESP32 is connected")
        print("  - Correct board/driver installed")
        print("\nFor Mac users, try:")
        print("  ls /dev/tty.usb*")
        print("  ls /dev/cu.usb*")
        print("\nFor Linux users, try:")
        print("  ls /dev/ttyUSB*")

if __name__ == "__main__":
    main()
