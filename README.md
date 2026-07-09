# 🖼️ Image Filter Studio (C++)
A console-based Image Filter Studio developed in **C++** as an Object-Oriented Programming semester project.
The application allows users to load JPG/PNG images, build a custom image-processing pipeline, apply multiple filters, preview images using ASCII art, and save the processed image.

## Features

### User Management
- Customer Registration & Login
- Admin Login
- Customer Blocking
- Customer Search
- Session History

### Image Processing
- Load JPG & PNG Images
- Save Processed Images
- ASCII Image Preview
- Dynamic Image Grid
- Filter Pipeline

### Image Filters
- Grayscale
- Invert
- Brightness Adjustment
- Contrast Stretch
- Red Channel
- Green Channel
- Blue Channel
- Box Blur
- Flip Horizontal
- Flip Vertical

## OOP Concepts Demonstrated

This project demonstrates core Object-Oriented Programming concepts including:
**Abstraction & inheritance**: abstract Filter base class with pure virtual apply(), overridden by 10 concrete filter classes; abstract User base class extended by Admin and Customer
**Polymorphism**: FilterSession stores a collection of Filter* and calls apply() polymorphically at runtime
**Encapsulation**: all class data is private, accessed via getters/setters
**Operator overloading**: operator+ (pixel blending) and operator<< (ASCII output) on Pixel
**Dynamic memory management**: Image stores a Pixel** grid allocated on the heap, with a proper deep-copy constructor and destructor
**Friend classes**: FilterSession is a friend of Image for direct pixel grid access

## How to build and run
```
 g++ -std=c++11 *.cpp -o ImageFilterStudio
 ./ImageFilterStudio
 ```
## Learning Outcomes
Through this project, I gained practical experience in:

- Designing software using Object-Oriented Programming principles
- Working with dynamic memory
- Building reusable class hierarchies
- Implementing runtime polymorphism
- Managing image data using pixel manipulation
- Reading and writing image files
