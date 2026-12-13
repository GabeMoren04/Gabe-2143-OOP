# P02 Image Tool

Gabriel Moreno Yegres  
CMPS 2143 Object-Oriented Programming

P02 reads a PNG, JPEG, or BMP image and saves it in the format selected by the output filename. It can convert the image to grayscale and open the result in the default viewer. Other filter options are validated and recorded in command-line order for P03.

## Build

Run these commands from the P02 directory. The first configuration downloads FTXUI.

~~~sh
cmake -S . -B build
cmake --build build
~~~

## Examples

~~~sh
# Convert the sample JPEG to grayscale.
./build/imgtool images/Hulda.jpg grayscale.png -g

# Save the source image as a BMP.
./build/imgtool images/Hulda.png copy.bmp

# Record three ordered operations, including two brightness values.
./build/imgtool images/Hulda.png ordered.png --brighten=-20 -g -b 15

# Error: rotation must be one of the supported angles.
./build/imgtool images/Hulda.png bad.png -r 45

# Error: the input file does not exist.
./build/imgtool images/missing.png bad.png
~~~

The grayscale example uses the supplied reference image in images/HuldaBW.png for comparison.

## Implementation

- Args validates the filenames and each option before returning the settings. A vector preserves the order of image operations.
- Image holds the STB buffer in a smart pointer with a custom deleter. It copies the RGB pixels into a grid and computes its dimensions from the grid.
- Saving clamps the channels when converting them to bytes. Image errors are reported with exceptions for the driver to handle.
