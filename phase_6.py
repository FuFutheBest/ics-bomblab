cnt = 0
for a1 in range(1, 0x3E8, 1):
    for a3 in range(a1 + 1, 0x3E8, 1):
        for a2 in range(a3 + 1, 0x3E8, 1):
            if (a3 * (8 + a1 + a2) - a2) == 0x64:
                print(f"a1={a1},a2={a2},a3={a3}")
                cnt += 1
print(f"cnt={cnt}")
