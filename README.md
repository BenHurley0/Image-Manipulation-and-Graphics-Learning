# Image Manipulation and Graphics Learning

## Overview

This project is a tool that loads the users image, applies a visual transformation, and generates a kaleidoscope output. 

## Features

* Accepts JPG/PNG images
* Three manipulation options:

    * **Flip** (vertical)
    * **Mirror** (horizontal)
    * **Invert Colors**
* Displays the original and manipulated versions
* Creates a 4‑panel kaleidoscope image

## Languages

* **C++** — user interface, file validation, executing Python
* **Python 3** — image processing

## Imports

* **OpenCV** — loading, transforming, and displaying images
* **NumPy** — graphics organization

## How It Works

1. The C++ program asks for an image and a manipulation option.
2. The program validates the input and calls the Python script with command-line arguments.
3. The Python script:

    * Applies the selected transformation
    * Displays the results
    * Builds a kaleidoscope by mirroring and flipping the manipulated image
4. The final kaleidoscope is shown and saved.

## Acknowledgments

Lisa Dion, a professor at the University of Vermont, provided me with the starter code for this project with a list of To-Do's to complete. This gave me a good guide on where to go next, as this was the first project that I worked on that involved graphics.