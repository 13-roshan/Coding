import os
import hashlib
from reportlab.pdfgen import canvas
from reportlab.lib.pagesizes import A4

# ============================================================
# SETTINGS
# ============================================================

INPUT_FILE = r"C:\Users\rosha\Downloads\river-point.mp4"
OUTPUT_PDF = r"C:\Users\rosha\Downloads\river_point_COMPLETE_binary.pdf"

# Number of bits printed on each line.
# Keep this divisible by 8.
BITS_PER_LINE = 120

PAGE_WIDTH, PAGE_HEIGHT = A4

LEFT_MARGIN = 30
RIGHT_MARGIN = 30
TOP_MARGIN = 35
BOTTOM_MARGIN = 30

FONT_NAME = "Courier"
FONT_SIZE = 5
LINE_HEIGHT = 6

# ============================================================
# ORIGINAL FILE INFORMATION
# ============================================================

file_size = os.path.getsize(INPUT_FILE)
total_bits = file_size * 8

print("=" * 60)
print("COMPLETE FILE -> BINARY PDF")
print("=" * 60)
print(f"Input:       {INPUT_FILE}")
print(f"File bytes:  {file_size:,}")
print(f"Total bits:  {total_bits:,}")
print()
print("IMPORTANT: There is NO bit limit in this program.")
print("Every byte of the input file will be processed.")
print()

# Calculate SHA-256 of original file
sha256 = hashlib.sha256()

with open(INPUT_FILE, "rb") as f:
    while True:
        chunk = f.read(1024 * 1024)

        if not chunk:
            break

        sha256.update(chunk)

original_hash = sha256.hexdigest()

print(f"Original SHA-256:")
print(original_hash)
print()

# ============================================================
# CREATE PDF
# ============================================================

pdf = canvas.Canvas(
    OUTPUT_PDF,
    pagesize=A4,
    pageCompression=1
)

page_number = 1
bits_written = 0

usable_height = (
    PAGE_HEIGHT
    - TOP_MARGIN
    - BOTTOM_MARGIN
    - 25
)

lines_per_page = int(usable_height // LINE_HEIGHT)


def start_page():
    global page_number

    pdf.setFont("Helvetica-Bold", 8)

    pdf.drawString(
        LEFT_MARGIN,
        PAGE_HEIGHT - 20,
        f"Raw Binary Dump - Page {page_number}"
    )

    pdf.setFont("Helvetica", 6)

    pdf.drawRightString(
        PAGE_WIDTH - RIGHT_MARGIN,
        PAGE_HEIGHT - 20,
        f"Source: {os.path.basename(INPUT_FILE)}"
    )

    pdf.setFont(FONT_NAME, FONT_SIZE)


start_page()

y = PAGE_HEIGHT - TOP_MARGIN
line_count = 0

# Buffer containing bits waiting to be printed
bit_buffer = ""

# Read file in chunks.
#
# This means even much larger files can be processed
# without converting the entire file into a gigantic
# Python string at once.
with open(INPUT_FILE, "rb") as f:

    while True:

        data = f.read(64 * 1024)

        if not data:
            break

        # Convert EVERY byte in this chunk to exactly 8 bits.
        #
        # Example:
        # 0x00 -> 00000000
        # 0x01 -> 00000001
        # 0xFF -> 11111111
        chunk_bits = ''.join(
            format(byte, '08b')
            for byte in data
        )

        bit_buffer += chunk_bits

        # Write complete lines
        while len(bit_buffer) >= BITS_PER_LINE:

            line = bit_buffer[:BITS_PER_LINE]

            bit_buffer = bit_buffer[BITS_PER_LINE:]

            pdf.drawString(
                LEFT_MARGIN,
                y,
                line
            )

            bits_written += len(line)

            y -= LINE_HEIGHT
            line_count += 1

            # Start a new PDF page when needed
            if line_count >= lines_per_page:

                pdf.setFont("Helvetica", 6)

                pdf.drawCentredString(
                    PAGE_WIDTH / 2,
                    15,
                    f"Page {page_number}"
                )

                pdf.showPage()

                page_number += 1
                line_count = 0
                y = PAGE_HEIGHT - TOP_MARGIN

                start_page()

        # Progress indicator
        percent = (
            bits_written / total_bits * 100
            if total_bits
            else 100
        )

        print(
            f"\rWritten: {bits_written:,} / "
            f"{total_bits:,} bits "
            f"({percent:.2f}%)",
            end="",
            flush=True
        )

# ============================================================
# WRITE FINAL PART
# ============================================================

# Normally this will be empty if BITS_PER_LINE is divisible
# by 8 and happens to divide the total bit count.
#
# But if anything remains, WRITE IT.
#
# DO NOT DISCARD IT.
if bit_buffer:

    pdf.drawString(
        LEFT_MARGIN,
        y,
        bit_buffer
    )

    bits_written += len(bit_buffer)

# Footer
pdf.setFont("Helvetica", 6)

pdf.drawCentredString(
    PAGE_WIDTH / 2,
    15,
    f"Page {page_number}"
)

pdf.save()

print()
print()
print("=" * 60)
print("PDF CREATION FINISHED")
print("=" * 60)

print(f"Expected bits: {total_bits:,}")
print(f"Written bits:  {bits_written:,}")

# ============================================================
# CRITICAL VERIFICATION
# ============================================================

if bits_written != total_bits:

    print()
    print("ERROR!")
    print("THE PDF DOES NOT CONTAIN ALL BITS.")
    print(
        f"Missing: {total_bits - bits_written:,} bits"
    )

    raise RuntimeError(
        "Binary PDF is incomplete!"
    )

print()
print("SUCCESS!")
print("ALL bits were written to the PDF.")
print()
print(f"Output:")
print(OUTPUT_PDF)

print()
print("Original file SHA-256:")
print(original_hash)

print()
print(
    "Keep this SHA-256 value. It can later be used "
    "to prove that a reconstructed MP4 is exactly "
    "identical to the original."
)