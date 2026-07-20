from PIL import Image
import os
import glob

input_folder = r"S:\videos\liz\moonFrames2"
output_file = r"S:\videos\liz\moon.bin"

width = 240
height = 240


def rgb565(r, g, b):
    return (
        ((r & 0xF8) << 8) |
        ((g & 0xFC) << 3) |
        (b >> 3)
    )


frames = sorted(
    glob.glob(input_folder + r"\*.png")
)
print("Found frames:", len(frames))

with open(output_file, "wb") as out:

    for frame in frames:

        print("Processing", frame)

        img = Image.open(frame)
        img = img.convert("RGB")
        img = img.resize((width, height))


        for y in range(height):
            for x in range(width):

                r, g, b = img.getpixel((x, y))

                pixel = rgb565(r, g, b)

                # RGB565 big endian
                out.write(pixel.to_bytes(2, "little"))


print("Done")