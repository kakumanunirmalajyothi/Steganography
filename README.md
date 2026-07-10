# 🔒 Steganography

A console-based **Steganography** application developed in **C programming** that securely hides and extracts secret text messages inside **BMP image files** using the **Least Significant Bit (LSB)** technique. This project demonstrates file handling, bit manipulation, binary file processing, and modular programming concepts in C.

---

## 📌 Project Overview

Steganography is the practice of concealing information within another file so that the existence of the hidden data is not noticeable. This project allows users to encode a secret message into a BMP image and later decode it to retrieve the original message.

---

## ✨ Features

- 🔐 Encode secret text into a BMP image
- 🔓 Decode hidden text from an encoded BMP image
- 🖼️ Supports 24-bit BMP image files
- ✔️ Validates input files before processing
- 📁 Generates a new encoded image without modifying the original
- ⚡ Efficient bit-level data embedding using the LSB technique
- 🧩 Modular implementation for easy maintenance

---

## 🛠️ Technologies Used

- **Programming Language:** C
- **Compiler:** GCC
- **Platform:** Linux (Ubuntu/WSL)
- **Concepts Used:**
  - File Handling
  - Bit Manipulation
  - Binary File Processing
  - Structures
  - Command Line Arguments
  - Modular Programming

---

## 📂 Project Structure

```
Steganography/
│── main.c
│── encode.c
│── decode.c
│── common.h
│── encode.h
│── decode.h
│── README.md
```

---

## ⚙️ How It Works

### Encoding Process

1. Read the source BMP image.
2. Verify the image has sufficient capacity.
3. Embed the secret message into the Least Significant Bits (LSBs) of image pixels.
4. Generate a new encoded BMP image.

### Decoding Process

1. Read the encoded BMP image.
2. Extract the hidden bits from the image.
3. Reconstruct and display the original secret message.

---

## ▶️ Compilation

```bash
gcc *.c -o steganography
```

---

## ▶️ Execution

### Encode a Secret Message

```bash
./steganography -e input.bmp secret.txt output.bmp
```

### Decode a Secret Message

```bash
./steganography -d output.bmp decoded.txt
```

---

## 📷 Sample Output

### Encoding

```
Encoding Successful!

Source Image : input.bmp
Secret File  : secret.txt
Output Image : output.bmp
```

### Decoding

```
Decoding Successful!

Recovered Message:
Hello, Embedded World!
```

---

## 💡 Concepts Covered

- File Handling
- Binary File Processing
- Bit Manipulation
- Structures
- Command Line Arguments
- Memory Management
- Modular Programming

---

## 🚀 Future Enhancements

- Support PNG image format
- Hide multiple files
- Password-protected encoding
- Encrypt data before embedding
- GUI-based interface
- Audio and video steganography support

---

## 🎯 Learning Outcomes

This project helped strengthen my understanding of:

- Binary file handling
- Image processing fundamentals
- Bitwise operations
- Data hiding techniques
- Secure information embedding
- Modular software design in C

---

## 👩‍💻 Author

**Nirmala Jyothi**

- GitHub: https://github.com/kakumanunirmalajyothi
- LinkedIn: www.linkedin.com/in/nirmalajyothi

---

## 📜 License

This project is developed for educational and learning purposes.
