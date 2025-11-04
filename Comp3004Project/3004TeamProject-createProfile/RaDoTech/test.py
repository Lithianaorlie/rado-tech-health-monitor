import os

def save_cpp_and_h_files_to_text(output_file):
    # Get the current working directory
    current_dir = os.getcwd()
    print(f"Scanning directory: {current_dir}")

    # List all files in the directory
    files = os.listdir(current_dir)
    
    # Filter for .cpp and .h files
    cpp_h_files = [file for file in files if file.endswith('.cpp') or file.endswith('.h')]
    
    if not cpp_h_files:
        print("No .cpp or .h files found in the current directory.")
        return

    # Open the output file for writing
    with open(output_file, 'w') as out_file:
        for file in cpp_h_files:
            try:
                out_file.write(f"\nContents of {file}:\n" + "-" * 40 + "\n")
                with open(file, 'r') as f:
                    out_file.write(f.read() + "\n")
                out_file.write("=" * 40 + "\n")
            except Exception as e:
                out_file.write(f"Error reading {file}: {e}\n")

    print(f"Contents saved to {output_file}")

if __name__ == "__main__":
    output_filename = "cpp_h_files_contents.txt"
    save_cpp_and_h_files_to_text(output_filename)
