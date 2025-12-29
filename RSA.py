from Crypto.Util.number import getPrime, GCD, getRandomRange

def prime_generation():
    print("\n1) 32 bits\n2) 64 bits\n3) 128 bits\n4) 512 bits\n5) 2048 bits")
    prime_option = int(input("\nSelect an option: "))

    match prime_option:
        case 1:
            bits = 32
            prime_number = getPrime(bits)
        case 2:
            bits = 64
            prime_number = getPrime(bits)
        case 3:
            bits = 128
            prime_number = getPrime(bits)
        case 4:
            bits = 512
            prime_number = getPrime(bits)
        case 5:
            bits = 2048
            prime_number = getPrime(bits)
                    
    print(f"\nNumber prime of {bits} bits: {prime_number}")
    
def keyRSA_generation(sizeNumber: int):
    p = getPrime(sizeNumber)
    q = getPrime(sizeNumber)
    
    n = p*q
    phi_n = (p-1)*(q-1)
    e = getRandomRange(2, phi_n)
    
    while e==3 or e==65537 or GCD(e, phi_n) != 1:
        e = e+1
    
    d = pow(e, -1, phi_n)
    
    print(f"\nPublic Key: ({e}, {n})")
    print(f"Private key: {d}")
    
def cipherRSA(r: int, e: int, n: int) -> int:
    return pow(r, e, n)

def decipherRSA(c: int, d: int, n: int) -> int:
    return pow(c, d, n)

if __name__ == "__main__":
    while(1):
        print(f"\n\t\t----- RSA CIPHER -----")
        print("\n1) Prime generation\n2) Key Generation\n3) Cipher\n4) Decipher\n5) Exit")
        option = int(input(f"Select an option: "))
        
        match option:
            case 1:     # Prime generation
                prime_generation()
            case 2:     # Key generation for RSA
                sizeNumber = int(input(f"\nSize of number: "))
                keyRSA_generation(sizeNumber)
            case 3:     # Cipher
                public_key = input(f"\nWrite a public key: ")
                clear_input = public_key.strip()[1:-1]
                parts = clear_input.split(",")
                e = int(parts[0].strip())
                n = int(parts[1].strip())
                r = int(input(f"Write message: ").strip(), 16)
                
                c = cipherRSA(r, e, n)
                print(f"\nC value: {c}")
            case 4:     # Decipher
                d = int(input(f"\nWrite a private key: "))
                n = int(input(f"Write n: "))
                c = int(input(f"Write C: "))
                
                m = decipherRSA(c, d, n)
                print(f"\nM value: 0x{hex(m)[2:].upper()}")
            case 5:
                exit()