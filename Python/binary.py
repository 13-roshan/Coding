# 1. Read the video's actual raw binary bytes directly into memory
with open(r"C:\Users\rosha\Downloads\river-point.mp4", "rb") as video_file:
    raw_binary_data = video_file.read()

# 'raw_binary_data' is now a bytes object containing the actual machine data
print(f"Total raw binary size: {len(raw_binary_data)} bytes")

# 2. Inspect the first 16 real raw bytes (displayed in hex format)
print("First 16 raw bytes:", list(raw_binary_data[:16]))

# 3. Save the exact raw binary data to a .bin file
with open("river-point.bin", "wb") as bin_file:
    bin_file.write(raw_binary_data)
