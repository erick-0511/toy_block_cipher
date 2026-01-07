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
    
def keyRSA_generation(sizeNumber: int) -> tuple:
    p = getPrime(sizeNumber)
    q = getPrime(sizeNumber)
    
    n = p*q
    phi_n = (p-1)*(q-1)
    e = getRandomRange(2, phi_n)
    
    while e==3 or e==65537 or GCD(e, phi_n) != 1:
        e = e+1
    
    d = pow(e, -1, phi_n)
    
    return (e, n), d
    
def cipherRSA(r: int, e: int, n: int) -> int:
    return pow(r, e, n)

def decipherRSA(c: int, d: int, n: int) -> int:
    return pow(c, d, n)

def saveKeys(publicKey: tuple, privateKey: tuple):
    with open("public_key.txt", "w") as publicFile:
        publicFile.write(str(publicKey))
        print(f"\nPublic key has been saved in 'public_key.txt'")
    
    with open("private_key.txt", "w") as privateFile:
        privateFile.write(str(privateKey) + "\n" + str(publicKey[1]))
        print(f"Private key has been saved in 'private_key.txt'")

def readPublicKey(publicKeyFile: str) -> tuple:
    with open(publicKeyFile, "r") as publicFile:
        e, n = map(int, publicFile.read().strip("()").split(","))
    return e, n

def readPrivateKey(privateKeyFile: str) -> tuple:
    with open(privateKeyFile, "r") as privateFile:
        d = int(privateFile.readline().strip())
        n = int(privateFile.readline().strip())
    return d, n
    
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
                publicKey, privateKey = keyRSA_generation(sizeNumber)
                option = int(input(f"Do you want to keep the pair of keys? (0: No, 1: Yes): "))
                if option == 1:
                    saveKeys(publicKey, privateKey)
                else:
                    print(f"\nPublic key: {publicKey}\nPrivate key: {privateKey}")
                    
            case 3:     # Cipher
                option = int(input(f"\nDo you want to read the public key from a file? (0: No, 1: Yes): "))
                if option == 1:
                    filename = input(f"File name: ")
                    e, n = readPublicKey(filename)
                else:
                    publicKey = input(f"\nWrite a public key: ")
                    clear_input = publicKey.strip("()")
                    parts = clear_input.split(",")
                    e = int(parts[0].strip())
                    n = int(parts[1].strip())
                    
                mFile = input(f"Key file name: ")
                with open(mFile, "r") as file:
                    r = int(file.read().strip(), 16)
                c = cipherRSA(r, e, n)
                
                with open("cipherRSA.txt", "w") as cfile:
                    cfile.write(str(c))
                print(f"\nC has been saved in 'cipherRSA.txt'")
                
            case 4:     # Decipher
                option = int(input(f"\nDo you want to read the private key from a file? (0: No, 1: Yes): "))
                if option == 1:
                    filename = input(f"File name: ")
                    d, n = readPrivateKey(filename)
                else:
                    d = int(input(f"\nWrite a private key: "))
                    n = int(input(f"Write n: "))
                    
                cFile = input(f"File encrypted by RSA: ")
                with open(cFile, "r") as file:
                    c = int(file.read().strip())
                m = decipherRSA(c, d, n)
                
                with open("decipherRSA.txt", "w") as mfile:
                    mfile.write("0x" + str(hex(m)[2:].upper()))
                print(f"\nM has been saved in 'decipherRSA.txt'")
                
            case 5:
                exit()