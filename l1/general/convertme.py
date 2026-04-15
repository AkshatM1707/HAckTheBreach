import random
import base64

def str_xor(secret, key):
    new_key = key
    i = 0
    while len(new_key) < len(secret):
        new_key = new_key + key[i]
        i = (i + 1) % len(key)        
    return "".join([chr(ord(secret_c) ^ ord(new_key_c)) for (secret_c, new_key_c) in zip(secret, new_key)])

# Further obfuscation of the flag
flag_parts = ["H", "T", "B", "{", "y", "o", "u", "_", "k", "n", "o", "w", "_", "b", "i", "n", "a", "r", "y", "}"]
shuffle_key = [17, 3, 8, 15, 0, 12, 19, 5, 9, 14, 2, 7, 11, 1, 10, 6, 18, 4, 16, 13]
flag_shuffled = [flag_parts[i] for i in shuffle_key]
flag = "".join(flag_shuffled)
key = "enkidu"
flag_enc = base64.b64encode(str_xor(flag, key).encode()).decode()

def reconstruct_flag(encoded_flag, key, shuffle_key):
    decrypted = str_xor(base64.b64decode(encoded_flag).decode(), key)
    flag_unshuffled = [None] * len(decrypted)
    for i, index in enumerate(shuffle_key):
        flag_unshuffled[index] = decrypted[i]
    return "".join(flag_unshuffled)


numbers = [random.choice(range(100, 1001)) for _ in range(3)]

correct_answers = 0
for num in numbers:
    print(f'If {num} is in decimal base, what is it in binary base?')
    ans = input('Answer: ')
    try:
        ans_num = int(ans, base=2)
        if ans_num == num:
            correct_answers += 1
        else:
            print(f'{ans_num} and {num} are not equal.')
    except ValueError:
        print('That isn\'t a binary number. Binary numbers contain only 1\'s and 0\'s')


if correct_answers == 3:
    flag = reconstruct_flag(flag_enc, key, shuffle_key)
    print('That is correct! Here\'s your flag: ' + flag)
else:
    print('You didn\'t answer all questions correctly. Try again!')