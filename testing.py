print("tools.py is running...")  # top-level code

def add(a, b):
    return a + b

def multiply(a, b):
    return a * b

print("Functions are ready!")

if __name__ == "__main__":
    # This only runs if you execute: python tools.py
    print("Running tools.py directly!")
    print("2 + 3 =", add(2, 3))
    print("2 * 3 =", multiply(2, 3))
