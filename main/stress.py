#!/usr/bin/env python3
import subprocess

subprocess.run("clang++ -O2 -std=c++23 gen.cpp -o gen", shell=True, check=True)
subprocess.run("clang++ -O2 -std=c++23 main_brute.cpp -o brute", shell=True, check=True)
subprocess.run("clang++ -O2 -std=c++23 -DLOCAL main.cpp -o main", shell=True, check=True)

test = 1
while True:
    inp = subprocess.check_output("./gen", text=True)
    open("in", "w").write(inp)

    ans_brute = subprocess.check_output("./brute", input=inp, text=True)
    open("out_brute", "w").write(ans_brute)

    try:
        ans_main = subprocess.check_output("./main", input=inp, text=True, timeout=2.0)
        open("out", "w").write(ans_main)
    except subprocess.TimeoutExpired:
        print(f"--> TLE at test {test}!")
        break
    except subprocess.CalledProcessError:
        print(f"--> RTE at test {test}!")
        break

    if ans_brute.split() != ans_main.split():
        print(f"--> WA at test {test}!")
        print(f"=== EXPECTED ===\n{ans_brute.strip()}")
        print(f"=== FOUND ===\n{ans_main.strip()}")
        break

    if test % 100 == 0:
        print(f"Passed {test} tests...")
    test += 1