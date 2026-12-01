import pymupdf
import av
import cv2
import io
import os
import sys
import time
import threading
import queue
import numpy as np
import sounddevice as sd


# ============================================================
# SETTINGS
# ============================================================

BINARY_PDF = r"C:\Users\rosha\Downloads\river_point_COMPLETE_binary.pdf"

WINDOW_NAME = "PDF Video Player"


# ============================================================
# CHECK PDF
# ============================================================

if not os.path.isfile(BINARY_PDF):
    print()
    print("ERROR: PDF NOT FOUND")
    print()
    print(BINARY_PDF)
    print()
    input("Press Enter to close...")
    sys.exit(1)


# ============================================================
# READ PDF AND RECONSTRUCT MP4 INTO RAM
# ============================================================

print()
print("=" * 70)
print("PDF -> RAM -> VIDEO")
print("=" * 70)
print()

print("Opening PDF...")
print()

try:
    pdf = pymupdf.open(BINARY_PDF)

except Exception as e:
    print("Could not open PDF:")
    print(e)
    input("Press Enter to close...")
    sys.exit(1)


total_pages = len(pdf)

print(f"PDF pages: {total_pages:,}")
print()
print("Reconstructing video in RAM...")
print()


# This is where the MP4 will exist.
# It exists ONLY in RAM.
video_bytes = bytearray()

bit_buffer = ""

total_bits = 0


for page_number, page in enumerate(pdf, start=1):

    text = page.get_text()

    for line in text.splitlines():

        line = line.strip()

        # Only binary lines are accepted.
        #
        # This automatically ignores:
        #
        # Raw Binary Dump - Page 1
        # Source: river-point.mp4
        # Page 1
        #
        # etc.

        if len(line) >= 8 and set(line) <= {"0", "1"}:

            total_bits += len(line)

            bit_buffer += line

            # Process all complete bytes.
            complete_length = (len(bit_buffer) // 8) * 8

            if complete_length > 0:

                complete_bits = bit_buffer[:complete_length]

                bit_buffer = bit_buffer[complete_length:]

                # Convert every group of 8 bits into one byte.
                for i in range(0, len(complete_bits), 8):

                    byte_value = int(
                        complete_bits[i:i + 8],
                        2
                    )

                    video_bytes.append(byte_value)


    percent = page_number / total_pages * 100

    print(
        f"\rPage {page_number:,}/{total_pages:,} "
        f"({percent:6.2f}%) | "
        f"RAM: {len(video_bytes):,} bytes",
        end="",
        flush=True
    )


pdf.close()

print()
print()


# ============================================================
# VALIDATE RESULT
# ============================================================

if len(bit_buffer) != 0:

    print("ERROR:")
    print("The PDF ended with an incomplete byte.")
    print()
    print(f"Remaining bits: {len(bit_buffer)}")

    input("Press Enter to close...")
    sys.exit(1)


print("=" * 70)
print("VIDEO RECONSTRUCTED SUCCESSFULLY IN RAM")
print("=" * 70)

print()

print(f"Bits extracted:  {total_bits:,}")
print(f"Bytes created:   {len(video_bytes):,}")

print()

print("No MP4 file has been created on your disk.")
print()


# ============================================================
# TURN RAM DATA INTO A SEEKABLE FILE
# ============================================================

ram_video = io.BytesIO(video_bytes)

ram_video.seek(0)

# Remove duplicate bytearray from RAM.
del video_bytes


# ============================================================
# OPEN MP4 DIRECTLY FROM RAM USING PYAV
# ============================================================

print("Opening video directly from RAM...")

try:

    media = av.open(ram_video)

except Exception as e:

    print()
    print("ERROR: Could not open reconstructed video.")
    print()
    print(e)

    ram_video.close()

    input("Press Enter to close...")
    sys.exit(1)


print("Video opened successfully.")
print()


# ============================================================
# FIND VIDEO AND AUDIO STREAMS
# ============================================================

video_stream = None
audio_stream = None


for stream in media.streams:

    if stream.type == "video" and video_stream is None:

        video_stream = stream

    elif stream.type == "audio" and audio_stream is None:

        audio_stream = stream


if video_stream is None:

    print("ERROR: No video stream found.")

    media.close()
    ram_video.close()

    input("Press Enter to close...")
    sys.exit(1)


# ============================================================
# VIDEO INFORMATION
# ============================================================

width = video_stream.codec_context.width
height = video_stream.codec_context.height


if video_stream.average_rate:

    fps = float(video_stream.average_rate)

else:

    fps = 30.0


if fps <= 0:

    fps = 30.0


print("Media information:")
print()

print(f"Video codec: {video_stream.codec_context.name}")
print(f"Resolution:  {width} x {height}")
print(f"FPS:         {fps:.3f}")


if audio_stream is not None:

    print(f"Audio codec: {audio_stream.codec_context.name}")

else:

    print("Audio:       No audio stream")


print()


# ============================================================
# AUDIO SETUP
# ============================================================

audio_queue = queue.Queue(maxsize=200)

stop_audio = threading.Event()


def audio_player():

    if audio_stream is None:
        return

    try:

        with sd.OutputStream(
            samplerate=44100,
            channels=2,
            dtype="float32"
        ) as output:

            while not stop_audio.is_set():

                try:

                    samples = audio_queue.get(timeout=0.1)

                except queue.Empty:

                    continue


                if samples is None:

                    break


                output.write(samples)


    except Exception as e:

        print()
        print("Audio playback error:")
        print(e)


# ============================================================
# START AUDIO THREAD
# ============================================================

audio_thread = None


if audio_stream is not None:

    audio_thread = threading.Thread(
        target=audio_player,
        daemon=True
    )

    audio_thread.start()


# ============================================================
# AUDIO RESAMPLER
# ============================================================

audio_resampler = None


if audio_stream is not None:

    audio_resampler = av.AudioResampler(
        format="fltp",
        layout="stereo",
        rate=44100
    )


# ============================================================
# CREATE VIDEO WINDOW
# ============================================================

cv2.namedWindow(
    WINDOW_NAME,
    cv2.WINDOW_NORMAL
)


# Don't create a window larger than necessary.
display_width = min(width, 1280)
display_height = min(height, 720)


cv2.resizeWindow(
    WINDOW_NAME,
    display_width,
    display_height
)


# ============================================================
# PLAYBACK
# ============================================================

print("=" * 70)
print("PLAYING")
print("=" * 70)

print()
print("Press Q to stop.")
print("Press ESC to stop.")
print()


start_clock = None
first_video_time = None

user_stopped = False


try:

    streams = [video_stream]

    if audio_stream is not None:

        streams.append(audio_stream)


    for packet in media.demux(streams):


        # ====================================================
        # VIDEO
        # ====================================================

        if packet.stream.type == "video":

            for frame in packet.decode():

                # --------------------------------------------
                # VIDEO TIMING
                # --------------------------------------------

                if frame.pts is not None:

                    frame_time = float(
                        frame.pts * frame.time_base
                    )

                    if first_video_time is None:

                        first_video_time = frame_time
                        start_clock = time.perf_counter()


                    target = frame_time - first_video_time

                    elapsed = (
                        time.perf_counter()
                        - start_clock
                    )

                    wait = target - elapsed

                    if wait > 0:

                        time.sleep(wait)


                # --------------------------------------------
                # CONVERT FRAME TO IMAGE
                # --------------------------------------------

                image = frame.to_ndarray(
                    format="bgr24"
                )


                # --------------------------------------------
                # SHOW FRAME
                # --------------------------------------------

                cv2.imshow(
                    WINDOW_NAME,
                    image
                )


                # --------------------------------------------
                # CHECK KEYS
                # --------------------------------------------

                key = cv2.waitKey(1) & 0xFF


                if key == ord("q") or key == 27:

                    user_stopped = True
                    break


            if user_stopped:

                break


        # ====================================================
        # AUDIO
        # ====================================================

        elif packet.stream.type == "audio":

            for audio_frame in packet.decode():

                if audio_resampler is None:

                    continue


                converted_frames = (
                    audio_resampler.resample(
                        audio_frame
                    )
                )


                for converted in converted_frames:

                    samples = converted.to_ndarray()

                    # PyAV planar stereo usually produces:
                    #
                    # (2, samples)
                    #
                    # sounddevice wants:
                    #
                    # (samples, 2)

                    if samples.ndim == 2:

                        samples = samples.T


                    samples = np.asarray(
                        samples,
                        dtype=np.float32
                    )


                    try:

                        audio_queue.put(
                            samples,
                            timeout=0.1
                        )

                    except queue.Full:

                        pass


except KeyboardInterrupt:

    user_stopped = True


except Exception as e:

    print()
    print("PLAYBACK ERROR:")
    print(e)


# ============================================================
# STOP AUDIO
# ============================================================

stop_audio.set()


if audio_thread is not None:

    try:

        audio_queue.put_nowait(None)

    except queue.Full:

        pass


    audio_thread.join(timeout=2)


# ============================================================
# CLEANUP
# ============================================================

cv2.destroyAllWindows()

media.close()

ram_video.close()


# ============================================================
# FINISHED
# ============================================================

print()
print()

print("=" * 70)

if user_stopped:

    print("VIDEO STOPPED")

else:

    print("VIDEO FINISHED")

print("=" * 70)

print()

print("The video was reconstructed from your PDF into RAM.")

print()

print("No reconstructed MP4 was saved to your storage.")

print()