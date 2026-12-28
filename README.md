# Cronch

### A from-scratch file compression tool written in C++.

Cronch is a personal software development project focused on learning and implementing file compression algorithms. The goal is to build a tool capable of reducing file sizes while preserving the original data, with the ability to decompress files back to their original state.

Rather than relying on an existing compression library, Cronch is being developed from the ground up to explore the underlying algorithms, data structures, and file-handling techniques involved in compression.

**Project status**: Work in progress. The current development focus is implementing Huffman coding and building the foundation for a working compression and decompression system.

### Goals

- Develop a functional lossless file compression tool.
- Implement compression algorithms from scratch.
- Support binary file input and output.
- Preserve original file contents during compression and decompression.
- Build an understanding of data structures, bit manipulation, and file serialization.
- Eventually expand beyond a basic Huffman implementation.

### Current Development

A graphical interface is currently being developed using Qt. The goal is to provide a user-friendly way to interact with Cronch without requiring command-line input.

### Huffman Coding

The initial compression algorithm is Huffman coding, a lossless compression algorithm that assigns variable-length bit sequences to individual byte values based on how frequently they occur.

Frequently occurring bytes receive shorter codes, while less common bytes receive longer codes. This can reduce the total number of bits required to represent a file.

The current implementation work includes:

 - [x] ~~Read files in binary mode~~.
 - [x] ~~Store file contents as a collection of bytes~~.
 - [x] ~~Count the frequency of each possible byte value~~.
 - [x] ~~Build a Huffman tree using a priority queue~~.
 - [ ] Generate Huffman codes by traversing the tree.
 - [ ] Serialize the required information into a file header.
 - [ ] Encode the original data into a compressed bitstream.
 - [ ] Handle bit padding and final output.
 - [ ] Implement decompression.
 - [ ] Verify decompressed files against their originals.

*Checklist reflects development progress and may change as the implementation evolves.*

### Graphical User Interface (GUI)

A graphical interface is currently being developed using ***Qt***. The goal is to provide a user-friendly way to interact with Cronch without requiring command-line input.

Planned interface functionality includes:
- Selecting files to compress or decompress.
- Choosing output locations.
- Displaying compression progress and results.
- Providing feedback when operations succeed or fail.

The GUI is being developed alongside the compression engine, with the intention of keeping the interface separate from the underlying compression logic.

### Planned Development

### 1. Complete Huffman Compression

Finish the initial compression pipeline, including code generation, bit-level writing, and header serialization.

### 2. Implement Decompression

Build the corresponding decompression process. The program should be able to reconstruct the original file using the information stored in the compressed file.

### 3. Testing and Validation

Test the compressor and decompressor with different types of files, including:

- Empty Files
- Small text files.
- Large text files.
- Binary files.
- Files containing repeated data.
- Files containing a wide variety of byte values.

The primary correctness test will be comparing the original file against its decompressed output.

### 4. Explore Additional Compression Algorithms

Once the Huffman implementation is functional, explore additional algorithms and techniques.

Potential future directions include:

- **LZ77:** A dictionary-based compression technique that identifies repeated sequences of data.
- **Deflate:** A compression algorithm that combines LZ77 with Huffman coding.

These are longer-term goals, not features currently supported by Cronch.

---

### Technologies and Concepts

**Languages:** C++  
**GUI Framework:** Qt

The project currently explores and applies:
- Binary file handling with std::ifstream and std::ofstream.
- STL containers, including std::vector and std::array.
- Priority queues and custom comparison logic.
- Trees and recursive traversal.
- Pointers and dynamic memory management.
- Object-oriented programming.
- Bit manipulation and binary data representation.
- File serialization.

### Screenshots

<img width="581" height="379" alt="CronchWindow" src="https://github.com/user-attachments/assets/e7d0f773-8233-4f7d-8253-cd0a5ed59469" />

*Just a representative of how it will look, not connected to the backend*

### Project Structure

The source code is maintained in the Cronch/ directory of this repository.

The project structure will continue to evolve as the implementation grows and responsibilities are separated into their own files.

### Project Notes

Cronch is primarily a learning project, but the intention is to develop it into a functional standalone compression utility.

The emphasis is on understanding how the underlying systems work, writing the implementations directly, and building something that can be tested against real files.

### The long-term goal is simple: make files smaller without losing a single bit of their original data.
