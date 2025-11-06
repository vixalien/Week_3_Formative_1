#!/usr/bin/env python3
import sensor_module
import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt
import time


def main():
    print("IoT Dashboard Monitoring")
    print("Monitoring sensors for 30 seconds...")
    print("Reading interval: 2 seconds\n")

    timestamps = []
    temperatures = []
    humidity = []
    battery_levels = []

    duration = 30
    interval = 2
    num_readings = duration // interval

    fig, (ax1, ax2, ax3) = plt.subplots(3, 1, figsize=(10, 8))
    fig.suptitle("IoT Sensor Monitoring Dashboard", fontsize=14, fontweight="bold")

    for i in range(num_readings):
        data = sensor_module.get_sensor_data()

        elapsed = i * interval
        timestamps.append(elapsed)
        temperatures.append(data["temperature"])
        humidity.append(data["humidity"])
        battery_levels.append(data["battery_level"])

        print(
            f"[{elapsed:4.1f}s] Temp: {data['temperature']:.1f}°C | "
            f"Humidity: {data['humidity']:.1f}% | "
            f"Battery: {data['battery_level']:.1f}%"
        )

        ax1.clear()
        ax1.plot(timestamps, temperatures, "r-", linewidth=2, marker="o")
        ax1.set_ylabel("Temperature (°C)", fontsize=10, fontweight="bold")
        ax1.set_title("Temperature Sensor", fontsize=11)
        ax1.grid(True, alpha=0.3)
        ax1.set_ylim(15, 35)

        ax2.clear()
        ax2.plot(timestamps, humidity, "b-", linewidth=2, marker="s")
        ax2.set_ylabel("Humidity (%)", fontsize=10, fontweight="bold")
        ax2.set_title("Humidity Sensor", fontsize=11)
        ax2.grid(True, alpha=0.3)
        ax2.set_ylim(20, 90)

        ax3.clear()
        ax3.plot(timestamps, battery_levels, "g-", linewidth=2, marker="^")
        ax3.set_ylabel("Battery Level (%)", fontsize=10, fontweight="bold")
        ax3.set_xlabel("Time (seconds)", fontsize=10, fontweight="bold")
        ax3.set_title("Battery Level", fontsize=11)
        ax3.grid(True, alpha=0.3)
        ax3.set_ylim(40, 110)

        plt.tight_layout()
        plt.savefig("iot_monitoring.png", dpi=150, bbox_inches="tight")

        if i < num_readings - 1:
            time.sleep(interval)

    print("\nMonitoring Complete")
    print(f"Total readings: {len(timestamps)}")
    print(f"Avg Temperature: {sum(temperatures) / len(temperatures):.1f}°C")
    print(f"Avg Humidity: {sum(humidity) / len(humidity):.1f}%")
    print(f"Avg Battery: {sum(battery_levels) / len(battery_levels):.1f}%")
    print(f"\nGraph saved to: iot_monitoring.png")


if __name__ == "__main__":
    main()
