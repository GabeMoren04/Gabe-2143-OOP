# P03 Image Tool Filter Pipeline

Gabriel Moreno Yegres  
CMPS 2143 Object-Oriented Programming

The image tool applies grayscale, brightness, horizontal and vertical flips, clockwise rotation, blur, and inversion. It applies filters in the order entered, then saves the image in the format indicated by the output filename.

## Build

From the P03 directory, run:

~~~sh
cmake -S . -B build
cmake --build build
~~~

The first configuration downloads FTXUI. The build creates the imgtool executable in the build directory.

## Example commands

~~~sh
./build/imgtool images/Hulda.jpg gray.png -g
./build/imgtool images/Hulda.png turn.png -r 90
./build/imgtool images/Hulda.png flipped-blurred.png -h -v -l
./build/imgtool images/Hulda.png brighten-first.png -b 40 --invert
./build/imgtool images/Hulda.png invert-first.png -i --brighten 40
~~~

Brightening before inversion tends to darken the negative because inversion turns brighter channels into darker ones, while brightening after inversion makes the negative brighter.

## Implementation

The factory maps each operation name to a constructor. The pipeline owns the resulting filters through unique pointers and calls each filter through the same interface. Quarter turns build a grid with swapped dimensions, and inversion replaces each channel with 255 minus its current value.
