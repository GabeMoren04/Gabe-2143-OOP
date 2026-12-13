# P04 Image Tool Templates and Kernels

Gabriel Moreno Yegres  
CMPS 2143 Object-Oriented Programming

P04 stores image pixels and convolution weights in Matrix templates. Color keeps
its RGB channels in range, and the filter factory creates both individual
filters and presets. Each preset is a pipeline that can be used as one filter.

## Build and test

Run these commands from the P04 directory. The first configuration downloads FTXUI.

~~~sh
cmake -S . -B build
cmake --build build
./build/imgtool --test
~~~

## Example commands

~~~sh
./build/imgtool images/Hulda.png sharpen.png --sharpen
./build/imgtool images/Hulda.png edges.png --edgeDetect
./build/imgtool images/Hulda.png sketch.png --preset sketch
./build/imgtool images/Hulda.png soft.png --preset soft
./build/imgtool images/Hulda.png crisp.png --preset crisp
~~~

My crisp preset smooths small variations with a Gaussian blur, sharpens
the remaining edges, and then adds 12 to each color channel.

## Extra credit

- Color::fromHSL converts HSL to RGB. Hue wraps in degrees, and saturation and lightness are fractions from 0 to 1.
- Matrix::map applies a callable to the elements and returns a new matrix of the callable's result type with the same dimensions.
- The wideBlur filter uses a 5×5 Gaussian kernel. Its weights sum to 1. The unit test checks a hand-built image with a known output and verifies that the border stays the same.

~~~sh
./build/imgtool images/Hulda.png wide.png --preset wideBlur
~~~

## Unit test output

~~~text
PASS Matrix rows
PASS Matrix cols
PASS Matrix at(1, 2)
PASS Matrix at(2, 0) throws
PASS Matrix wrong value count throws
PASS Matrix forEach doubles
PASS Color clamps in constructor
PASS Color + int clamps
PASS Color * 0.5
PASS Color fromHex
PASS Color fromHex bad input throws
PASS Color operator[] green
PASS sharpen sums to 1 (within 0.000000)
PASS edgeDetect sums to 0 (within 0.000000)
PASS 2x2 kernel throws
PASS nested pipeline name
PASS nested pipeline applies in order
PASS Matrix<double> mutates weights (within 0.000000)
PASS Matrix<Color> const access
PASS Default matrix is empty
PASS Zero-column matrix is empty
PASS Matrix equality checks shape
PASS Matrix rejects negative index
PASS Matrix rejects negative shape
PASS Matrix stream format
PASS Color default is black
PASS Color addition saturates high
PASS Color subtraction saturates low
PASS Color plus negative delta
PASS Color scaled high
PASS Color scaled on the left
PASS Color equality
PASS Color inequality
PASS Color accepts uppercase hex
PASS Color rejects malformed hex
PASS Color rejects fourth channel
PASS Luminance preserves gray
PASS Color stream format
PASS Box blur sums to 1 (within 0.000000)
PASS Gaussian blur sums to 1 (within 0.000000)
PASS Emboss sums to 1 (within 0.000000)
PASS Gaussian filters a hand-built grid
PASS Clockwise rotation of a rectangle
PASS Crisp preset expands in order
PASS Factory rejects unknown preset
PASS HSL red
PASS HSL green
PASS HSL neutral gray
PASS HSL wraps negative hue
PASS HSL rejects saturation above 1
PASS Matrix map changes element type
PASS Matrix map leaves original alone
PASS Matrix map preserves empty shape
PASS Wide Gaussian has size 5
PASS Wide Gaussian sums to 1 (within 0.000000)
PASS 5x5 Gaussian convolution changes center and preserves border
ALL PASS: 56 passed, 0 failed
~~~
