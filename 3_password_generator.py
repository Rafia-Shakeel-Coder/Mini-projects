"""SecurePass: Password Generator and Strength Checker
Developer: Rafia Shakeel (BSSE, 5th Semester)
Email: rafaishakeel1209@gmail.com
"""
import math
import os
import secrets
import string
from getpass import getpass

RESET, BOLD = "\033[0m", "\033[1m"
RED, GREEN, YELLOW = "\033[91m", "\033[92m", "\033[93m"
PINK, CYAN = "\033[95m", "\033[96m"

SYMBOLS = "!@#$%^&*()-_=+?"
AMBIGUOUS = "O0Il1|"
COMMON = {"password", "123456", "12345678", "qwerty", "iloveyou",
          "admin", "pakistan", "password123"}
WORDS = ("apple river cloud tiger mango stone ocean candle forest rocket "
         "silver garden planet window bridge falcon honey lemon meadow pearl "
         "sunset winter island copper marble violet breeze dragon puzzle anchor "
         "saffron orbit lantern pepper valley comet walnut harbor ribbon glacier").split()


def color(text, code):
    return f"{code}{text}{RESET}"


def ask_number(message, low, high):
    while True:
        value = input(color(message, YELLOW)).strip()
        if value.isdecimal() and low <= int(value) <= high:
            return int(value)
        print(color(f"{low} se {high} ke darmiyan number likhein.", RED))


def ask_yes(message):
    return input(color(message + " (Y/n): ", YELLOW)).strip().lower() != "n"


def generate(length, groups):
    """Har selected group se kam az kam ek character."""
    everything = "".join(groups)
    chars = [secrets.choice(g) for g in groups]
    chars += [secrets.choice(everything) for _ in range(length - len(groups))]
    secrets.SystemRandom().shuffle(chars)
    return "".join(chars)


def estimate_bits(password):
    pools = (string.ascii_lowercase, string.ascii_uppercase,
             string.digits, string.punctuation + " ")
    size = sum(len(p) for p in pools if any(c in p for c in password))
    return len(password) * math.log2(size) if size else 0


def show_strength(bits):
    if bits < 40:
        label, code, blocks = "Weak", RED, 5
    elif bits < 60:
        label, code, blocks = "Medium", YELLOW, 10
    elif bits < 80:
        label, code, blocks = "Strong", GREEN, 15
    else:
        label, code, blocks = "Very Strong", CYAN, 20
    bar = "#" * blocks + "-" * (20 - blocks)
    print(color(f"   [{bar}] {label} (~{bits:.0f} bits)", code))


def password_menu():
    length = ask_number("Length (8-64): ", 8, 64)
    options = [("Small letters", string.ascii_lowercase),
               ("Capital letters", string.ascii_uppercase),
               ("Numbers", string.digits),
               ("Symbols", SYMBOLS)]
    groups = [chars for name, chars in options if ask_yes(name + "?")]
    if not groups:
        print(color("Kam az kam ek option select karein.", RED))
        return
    if ask_yes("Milte julte characters (O, 0, l, 1) hata dein?"):
        groups = ["".join(c for c in g if c not in AMBIGUOUS) for g in groups]
    count = ask_number("Kitne passwords (1-10): ", 1, 10)
    pool = len("".join(groups))
    for i in range(1, count + 1):
        print(color(f"\n{i}. ", PINK) + color(generate(length, groups), BOLD))
        show_strength(length * math.log2(pool))


def passphrase_menu():
    count = ask_number("Kitne words (5-8): ", 5, 8)
    # har word ke saath random digit, taake andaza lagana mushkil ho
    words = [secrets.choice(WORDS).capitalize() + str(secrets.randbelow(10))
             for _ in range(count)]
    print("\n" + color("-".join(words), BOLD))
    show_strength(count * math.log2(len(WORDS) * 10))


def check_menu():
    password = getpass("Password likhein (screen par nazar nahi aayega): ")
    if not password:
        print(color("Kuch nahi likha.", RED))
        return
    if password.lower() in COMMON:
        print(color("Yeh bohat common password hai, foran badal dein!", RED))
        return
    show_strength(estimate_bits(password))
    tips = []
    if len(password) < 12:
        tips.append("Kam az kam 12 characters rakhein")
    if not any(c.isupper() for c in password):
        tips.append("Capital letter add karein")
    if not any(c.isdigit() for c in password):
        tips.append("Number add karein")
    if not any(c in string.punctuation for c in password):
        tips.append("Symbol add karein")
    for tip in tips:
        print(color("   - " + tip, YELLOW))


def main():
    os.system("")  # Windows terminal mein colors on karta hai
    actions = {"1": password_menu, "2": passphrase_menu, "3": check_menu}
    while True:
        print(color("\n" + "=" * 44, CYAN))
        print(color("   SECUREPASS  -  Password Generator", PINK + BOLD))
        print(color("        by Rafia Shakeel", PINK))
        print(color("=" * 44, CYAN))
        print(color("1.", GREEN), "Strong password banayein")
        print(color("2.", GREEN), "Yaad rehne wala passphrase")
        print(color("3.", GREEN), "Password ki strength check karein")
        print(color("0.", RED), "Exit")
        choice = input(color("Choice: ", YELLOW)).strip()
        if choice == "0":
            print(color("Allah Hafiz!", GREEN))
            break
        if choice in actions:
            actions[choice]()
        else:
            print(color("Ghalat option.", RED))


if __name__ == "__main__":
    main()
