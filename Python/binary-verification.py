import fitz
import hashlib
import os
import sys


# ============================================================
# SETTINGS
# ============================================================

# Original video
ORIGINAL_MP4 = r"C:\Users\rosha\Downloads\river-point.mp4"

# PDF containing the complete binary dump
BINARY_PDF = r"C:\Users\rosha\Downloads\river_point_COMPLETE_binary.pdf"


# ============================================================
# CHECK THAT FILES EXIST
# ============================================================

if not os.path.isfile(ORIGINAL_MP4):
    print("ERROR: Original MP4 was not found:")
    print(ORIGINAL_MP4)
    sys.exit(1)

if not os.path.isfile(BINARY_PDF):
    print("ERROR: Binary PDF was not found:")
    print(BINARY_PDF)
    sys.exit(1)


# ============================================================
# SHA-256 FUNCTION
# ============================================================

def calculate_file_sha256(filename):

    sha256 = hashlib.sha256()

    with open(filename, "rb") as f:

        while True:

            chunk = f.read(1024 * 1024)

            if not chunk:
                break

            sha256.update(chunk)

    return sha256.hexdigest()


# ============================================================
# GET ORIGINAL VIDEO INFORMATION
# ============================================================

original_size = os.path.getsize(ORIGINAL_MP4)

expected_bits = original_size * 8


print()
print("=" * 70)
print("        PDF BINARY vs ORIGINAL MP4 VERIFICATION")
print("=" * 70)
print()

print("Original video:")
print(ORIGINAL_MP4)

print()

print(f"Original size: {original_size:,} bytes")
print(f"Expected bits: {expected_bits:,} bits")

print()


# ============================================================
# CALCULATE ORIGINAL VIDEO SHA-256
# ============================================================

print("Calculating original MP4 SHA-256...")

original_hash = calculate_file_sha256(ORIGINAL_MP4)

print()
print("Original MP4 SHA-256:")
print(original_hash)

print()


# ============================================================
# OPEN PDF
# ============================================================

print("Opening binary PDF...")

try:

    pdf = fitz.open(BINARY_PDF)

except Exception as e:

    print()
    print("ERROR: Could not open PDF.")
    print(e)

    sys.exit(1)


total_pages = len(pdf)

print(f"PDF pages: {total_pages:,}")
print()

print("Reading binary data from PDF...")
print()


# ============================================================
# CREATE HASH FOR DATA EXTRACTED FROM PDF
# ============================================================

pdf_data_hash = hashlib.sha256()

total_bits = 0

total_bytes = 0

binary_lines = 0

# This stores only bits that haven't yet formed
# a complete byte.
bit_buffer = ""


# ============================================================
# READ EVERY PAGE
# ============================================================

for page_number, page in enumerate(pdf, start=1):

    text = page.get_text()

    lines = text.splitlines()

    for line in lines:

        line = line.strip()

        # ----------------------------------------------------
        # IMPORTANT
        #
        # The PDF contains things such as:
        #
        # Raw Binary Dump - Page 1
        # Source: river-point.mp4
        # Page 1
        #
        # We must NOT interpret those as video binary.
        #
        # The actual binary lines contain ONLY 0 and 1
        # and are at least 8 characters long.
        # ----------------------------------------------------

        if (
            len(line) >= 8
            and
            set(line) <= {"0", "1"}
        ):

            binary_lines += 1

            total_bits += len(line)

            bit_buffer += line


            # ------------------------------------------------
            # Convert complete groups of 8 bits into bytes
            # ------------------------------------------------

            complete_bit_count = (
                len(bit_buffer) // 8
            ) * 8


            if complete_bit_count > 0:

                complete_bits = (
                    bit_buffer[:complete_bit_count]
                )

                bit_buffer = (
                    bit_buffer[complete_bit_count:]
                )


                # --------------------------------------------
                # Convert binary to bytes
                #
                # Example:
                #
                # 01100001 -> 0x61
                # --------------------------------------------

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


                total_bytes += len(byte_data)


                # --------------------------------------------
                # IMPORTANT:
                #
                # We DO NOT save these bytes as another MP4.
                #
                # They exist temporarily in RAM and are sent
                # directly into SHA-256.
                # --------------------------------------------

                pdf_data_hash.update(byte_data)


    # --------------------------------------------------------
    # Progress
    # --------------------------------------------------------

    percent = (
        page_number
        / total_pages
        * 100
    )


    print(
        f"\rProcessed PDF page "
        f"{page_number:,}/{total_pages:,} "
        f"({percent:.2f}%)",
        end="",
        flush=True
    )


pdf.close()


print()
print()


# ============================================================
# FINAL PDF HASH
# ============================================================

pdf_hash = pdf_data_hash.hexdigest()


# ============================================================
# DISPLAY RESULTS
# ============================================================

print("=" * 70)
print("RESULTS")
print("=" * 70)

print()

print(f"Expected bits:     {expected_bits:,}")
print(f"PDF bits found:    {total_bits:,}")

print()

print(f"Expected bytes:    {original_size:,}")
print(f"PDF bytes decoded: {total_bytes:,}")

print()

print(f"Binary lines read: {binary_lines:,}")

print()


print("ORIGINAL MP4 SHA-256:")
print(original_hash)

print()

print("PDF BINARY SHA-256:")
print(pdf_hash)

print()


# ============================================================
# PERFORM ALL VERIFICATION CHECKS
# ============================================================

failed = False


# ------------------------------------------------------------
# CHECK 1
# Leftover bits
# ------------------------------------------------------------

if len(bit_buffer) != 0:

    print("FAILED CHECK:")
    print(
        "The PDF ended with bits that do not form "
        "a complete byte."
    )

    print(
        f"Leftover bits: {len(bit_buffer)}"
    )

    print()

    failed = True


# ------------------------------------------------------------
# CHECK 2
# Total number of bits
# ------------------------------------------------------------

if total_bits != expected_bits:

    print("FAILED CHECK:")
    print("The number of bits is different.")

    print(
        f"Expected: {expected_bits:,}"
    )

    print(
        f"Found:    {total_bits:,}"
    )

    print(
        f"Difference: "
        f"{total_bits - expected_bits:+,}"
    )

    print()

    failed = True


# ------------------------------------------------------------
# CHECK 3
# Total bytes
# ------------------------------------------------------------

if total_bytes != original_size:

    print("FAILED CHECK:")
    print("The number of reconstructed bytes is different.")

    print(
        f"Expected: {original_size:,}"
    )

    print(
        f"Found:    {total_bytes:,}"
    )

    print()

    failed = True


# ------------------------------------------------------------
# CHECK 4
# SHA-256
# ------------------------------------------------------------

if pdf_hash != original_hash:

    print("FAILED CHECK:")
    print("SHA-256 hashes are different.")

    print()
    print(
        "This means at least one bit in the PDF is "
        "missing, changed, added, or out of order."
    )

    print()

    failed = True


# ============================================================
# FINAL ANSWER
# ============================================================

print("=" * 70)

if failed:

    print("VERIFICATION FAILED")

    print("=" * 70)

    print()

    print(
        "The PDF binary is NOT an exact "
        "byte-for-byte representation of the original MP4."
    )

else:

    print("SUCCESS - 100% MATCH")

    print("=" * 70)

    print()

    print(
        "The binary data extracted from the PDF is "
        "BYTE-FOR-BYTE IDENTICAL to the original MP4."
    )

    print()

    print("Verified:")

    print("  [OK] Total bit count matches")
    print("  [OK] Total byte count matches")
    print("  [OK] No incomplete byte")
    print("  [OK] SHA-256 matches")

    print()

    print(
        "Therefore the PDF contains all of the binary "
        "information required to reproduce the original video."
    )


print()
print("No reconstructed video was saved.")
print()