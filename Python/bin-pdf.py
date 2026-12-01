import os
from reportlab.lib.pagesizes import letter
from reportlab.platypus import SimpleDocTemplate, Paragraph, Spacer
from reportlab.lib.styles import getSampleStyleSheet, ParagraphStyle
from reportlab.lib import colors

# 1. Define input video path and output PDF path
video_path = r"C:\Users\rosha\Downloads\river-point.mp4"
output_pdf = r"C:\Users\rosha\Downloads\river_point_binary.pdf"

print("Reading video file and extracting raw bits...")

# 2. Extract raw bits (0s and 1s)
with open(video_path, "rb") as video_file:
    raw_binary_data = video_file.read()

# Convert every byte to 8 bits
all_bits = "".join(f"{byte:08b}" for byte in raw_binary_data)
print(f"Extracted {len(all_bits)} total bits.")

# 3. Setup PDF document layout
doc = SimpleDocTemplate(
    output_pdf,
    pagesize=letter,
    rightMargin=36,
    leftMargin=36,
    topMargin=36,
    bottomMargin=36
)

styles = getSampleStyleSheet()
title_style = ParagraphStyle(
    'TitleStyle',
    parent=styles['Heading1'],
    fontName='Helvetica-Bold',
    fontSize=14,
    textColor=colors.HexColor('#0284c7'),
    spaceAfter=10
)

binary_style = ParagraphStyle(
    'BinaryStyle',
    fontName='Courier',
    fontSize=8,
    leading=10,
    textColor=colors.HexColor('#38bdf8'),
    wordWrap='CJK'  # Wrap continuous string of bits across lines
)

story = []
story.append(Paragraph("Raw Video Binary Stream Dump (0s & 1s)", title_style))
story.append(Paragraph(f"File Source: river-point.mp4 | Total Bits: {len(all_bits)}", styles['Normal']))
story.append(Spacer(1, 15))

# 4. Process string into PDF chunks (limiting to first 500,000 bits for quick rendering, or full string)
# Note: Rendering all 11M bits to PDF will take ~2 mins and create ~2,500 pages.
print("Generating PDF file... Please wait...")
story.append(Paragraph(all_bits[:500000], binary_style))

doc.build(story)
print(f"Successfully created PDF: {output_pdf}")