import pymupdf as fitz
import subprocess
import os
import sys


# ============================================================
# SETTINGS
# ============================================================

BINARY_PDF = r"C:\Users\rosha\Downloads\river_point_COMPLETE_binary.pdf"

FFPLAY = "ffplay"


# ============================================================
# CHECK PDF
# ============================================================

if not os.path.isfile(BINARY_PDF):
    print("ERROR: PDF was not found:")
    print(BINARY_PDF)
    sys.exit(1)


# ============================================================
# OPEN PDF
# ============================================================

print()
print("=" * 65)
print("       PLAY VIDEO DIRECTLY FROM BINARY PDF")
print("=" * 65)
print()

print("PDF:")
print(BINARY_PDF)
print()

try:
    pdf = fitz.open(BINARY_PDF)

except Exception as e:
    print("ERROR: Could not open PDF.")
    print(e)
    sys.exit(1)


print(f"PDF pages: {len(pdf):,}")
print()


# ============================================================
# START FFPLAY
# ============================================================

print("Starting FFplay...")
print()

try:

    player = subprocess.Popen(
        [
            FFPLAY,

            # Automatically exit when playback finishes
            "-autoexit",

            # Reduce console output
            "-loglevel",
            "warning",

            # Read media from stdin
            "-i",
            "pipe:0"
        ],

        stdin=subprocess.PIPE
    )

except FileNotFoundError:

    print("ERROR: FFplay was not found.")
    print()
    print("Make sure FFmpeg/FFplay is installed")
    print("and available in your PATH.")

    pdf.close()
    sys.exit(1)


# ============================================================
# BINARY BUFFER
# ============================================================

# This holds only a small amount of binary data.
#
# We DO NOT reconstruct the entire MP4 in RAM.
# We DO NOT create another MP4 on disk.

bit_buffer = ""

total_bits = 0
total_bytes_sent = 0


# ============================================================
# READ PDF PAGE BY PAGE
# ============================================================

print("Reading PDF and streaming bytes to FFplay...")
print()

try:

    for page_number, page in enumerate(pdf, start=1):

        # Extract text from this page
        text = page.get_text()

        for line in text.splitlines():

            line = line.strip()

            # ------------------------------------------------
            # Our PDF contains:
            #
            # Raw Binary Dump - Page 1
            # Source: river-point.mp4
            # Page 1
            #
            # Those must NOT be sent to FFplay.
            #
            # Actual video data lines contain ONLY
            # characters 0 and 1.
            # ------------------------------------------------

            if (
                len(line) >= 8
                and
                set(line) <= {"0", "1"}
            ):

                total_bits += len(line)

                bit_buffer += line


                # ============================================
                # PROCESS COMPLETE BYTES
                # ============================================

                complete_bit_count = (
                    len(bit_buffer) // 8
                ) * 8


                if complete_bit_count:

                    complete_bits = (
                        bit_buffer[:complete_bit_count]
                    )

                    bit_buffer = (
                        bit_buffer[complete_bit_count:]
                    )


                    # ========================================
                    # CONVERT BITS -> BYTES
                    # ========================================

                    byte_data = bytes(

                        int(
                            complete_bits[i:i + 8],
                            2
                        )

                        for i in range(
                            0,
                            len(complete_bits),
                            8
                        )
                    )


                    # ========================================
                    # SEND BYTES DIRECTLY TO FFPLAY
                    # ========================================

                    if player.stdin is not None:

                        player.stdin.write(byte_data)


                    total_bytes_sent += len(byte_data)


        # ================================================
        # PROGRESS
        # ================================================

        percent = (
            page_number
            / len(pdf)
            * 100
        )

        print(
            f"\rPDF page "
            f"{page_number:,}/{len(pdf):,} "
            f"({percent:6.2f}%) | "
            f"Bytes sent: {total_bytes_sent:,}",
            end="",
            flush=True
        )


# ============================================================
# USER CLOSED PLAYER
# ============================================================

except BrokenPipeError:

    print()
    print()
    print("FFplay was closed before the PDF finished streaming.")


# ============================================================
# OTHER ERRORS
# ============================================================

except Exception as e:

    print()
    print()
    print("ERROR while streaming:")
    print(e)


# ============================================================
# CLEANUP
# ============================================================

finally:

    pdf.close()

    if player.stdin is not None:

        try:
            player.stdin.close()

        except BrokenPipeError:
            pass


print()
print()


# ============================================================
# CHECK FINAL BYTE
# ============================================================

if bit_buffer:

    print(
        "WARNING: Binary data ended with "
        f"{len(bit_buffer)} incomplete bits."
    )

    print()


# ============================================================
# WAIT FOR FFPLAY
# ============================================================

print("Waiting for FFplay...")

player.wait()


# ============================================================
# FINISHED
# ============================================================

print()
print("=" * 65)
print("FINISHED")
print("=" * 65)

print()

print(f"Binary bits processed: {total_bits:,}")
print(f"Bytes sent to FFplay:  {total_bytes_sent:,}")

print()

print("No reconstructed MP4 was saved to disk.")
print()