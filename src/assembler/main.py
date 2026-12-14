import sys
import re

def main():
    args = sys.argv
    global showlogs

    if len(args) == 1:
        print("Assembler - v1.1")

    if "--help" in args:
        help()

    if "--showlogs" in args:
        showlogs = True
    else: showlogs = False

    if "--build" in args:
        idx = args.index("--build")
        inputf = args[idx+1]
        outputf = args[idx+2]

        tokens = tokenize(inputf)
        compile(tokens, outputf)

    if "--read" in args:
        idx = args.index("--read")
        path = args[idx+1]

        read(path)

def help():
    print("Flags:")
    print("--help | list arguments/flags")
    print("--showlogs | Show compile logs")
    print("--build <inputf> <outputf> | compile a file.")
    print("--read | read a raw binary file as hexadecimal bytes")

def read(path):
    with open(path, "rb") as f:
        print(f"{path}:")
        print(f.read().hex(" ").upper())

HEX_MAP = {
    # Sections
    ".program": 0x01,
    ".data": 0x02,

    # Instructions
    "halt": 0x00,
    "imov": 0x0A,
    "mov": 0x0B,
    "iadd": 0x0C,
    "add": 0x0D,
    "isub": 0x0E,
    "sub": 0x0F,
    "imul": 0x10,
    "mul": 0x11,
    "idiv": 0x12,
    "div": 0x13,
    "icmp": 0x14,
    "cmp": 0x15,
    "ijmp": 0x16,

    # Registers
    "r1": 0x00,
    "r2": 0x01,
    "r3": 0x02,
    "r4": 0x03,
    "r5": 0x04,
    "r6": 0x05,
    "r7": 0x06,
    "r8": 0x07,
}

pattern = r'"[^"]*"|\.[a-zA-Z_][a-zA-Z0-9_]*|0[xX][0-9a-fA-F]+|-?\d+|[a-zA-Z_][a-zA-Z0-9_]*|[:,()\[\]+\-]'

def tokenize(path):
    with open(path, "r") as f:
        source = f.read()

    source = re.sub(r';;.*', '', source)
    return re.findall(pattern, source)

def compile(tokens: list[str], output):
    tokencnt = len(tokens)

    # Round 1
    currentAddress = 0;
    index = 0
    base = 8192

    labels = {}

    while index < len(tokens):
        token = tokens[index]
        next_token = tokens[index + 1] if index + 1 < len(tokens) else None

        if next_token == ":":
            labels[token] = base + currentAddress
            index += 2
            continue
        if token in HEX_MAP:
            currentAddress += 1
            index += 1
            continue
        if token.startswith("0x") or token.isdigit():
            currentAddress += 2
            index += 1
            continue

        if token == ",":
            index +=1
            continue
        if next_token != ":":
            currentAddress+=2
            index+=1
            continue
        index+=1

    if showlogs == True:
        print(f"Scanning completed: {currentAddress} bytes | {len(labels)} labels:")
        print(labels)

    # Round 2
    index = 0

    with open(output, "w") as f:
        f.write("")
        if showlogs == True:
            print(f"Created file '{output}'")

    with open(output, "ab") as f:
        while index < len(tokens):
            token = tokens[index]
            next_token = tokens[index + 1] if index + 1 < len(tokens) else None

            if token == "," or token == ":":
                index += 1
                continue

            if token in labels and next_token == ":":
                index+=1
                continue

            if token in HEX_MAP:
                byte_data = HEX_MAP[token].to_bytes(1, "little")

            elif token in labels:
                address = labels[token]
                byte_data = address.to_bytes(2, "little")

            elif token.startswith("0x") or token.isdigit():
                val = int(token, 0)

                if not 0 <= val <= 65535:
                    print(f"Error: Number out of 16 bit range: {token}")
                    sys.exit(1)

                byte_data = val.to_bytes(2, "little")

            else:
                print(f"Error: Unknown token '{token}'")
                print(tokens)
                sys.exit(1)

            f.write(byte_data)
            index += 1
            if showlogs == True:
                print(f"[{index}/{tokencnt}] '{token}' written as '{byte_data}'")


if __name__ == '__main__':
    main()
