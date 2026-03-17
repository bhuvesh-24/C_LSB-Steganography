                                            LSB STEGANOGRAPHY SYSTEM


Author : Bhuvesh Bhagwanani
Language : C
Files : main.c, encode.c, encode.h, decode.c, decode.h, common.h, types.h


Description :
--------------

This project is a console-based Steganography system implemented in C. It allows users
to hide secret text messages within BMP image files using the Least Significant Bit (LSB)
substitution method. The original image quality is preserved, making the hidden data
invisible to the naked eye.

The process involves:
    - BMP Header validation (Signature/Offset)
    - Secret Message size encoding
    - Byte-by-byte LSB manipulation
    - Output image generation (.bmp)

Prerequisites: 
    - Arrays
    - Structures 
    - Functions 
    - Files concepts
    - Enums
    - Encryption - Decryption 
    - 2D array concepts


The program uses:
    - Bitwise Operations (AND, OR, Shifting)
    - File Pointers (Binary I/O)
    - Command Line Arguments
    - Memory Management
    - Modular design (separate encoding and decoding logic)
    - String and Buffer handling
    
Features :
-----------
   1. Encode secret text into a BMP image
   2. Decode hidden messages from a BMP image
   3. Supports variable message lengths
   4. Password/Magic String protection for data integrity
   5. Error handling for file size and format compatibility
   6. Detailed console logs for the encoding/decoding process

How it works :
-----------
    • Encoding → The LSB of each color byte (R, G, B) is replaced with one bit of the secret data.
    • Header Check → Verifies the source is a valid 24-bit BMP file before processing.
    • Data Retrieval → The decoder reads the LSBs to reconstruct the secret message length and text.

Sample Flow :
-----------
./stego -e beautiful.bmp secret.txt output.bmp (Encoding)
./stego -d output.bmp decoded.txt (Decoding)

Compilation :
-----------
gcc main.c encode.c decode.c -o stego (OR) gcc *.c

Summary :
-----------
A security-focused tool demonstrating low-level bit manipulation, binary file
structure analysis, and data hiding techniques in C.



                                    ===============================
                                             END OF README
                                    ===============================
