def f(a1, a2):
    assert a1 >= a2
    if a2 == 0 or a1 == a2:
        return 1
    return f(a1 - 1, a2 - 1) + f(a1 - 1, a2)


def main():
    cnt = 0
    for a1 in range(0x14 + 1):
        for a2 in range(0, a1 + 1, 1):
            if f(a1, a2) == 0x1F48:
                print(f"ans: a1 = {a1}, a2 = {a2}")
                cnt += 1
    print(f"cnt = {cnt}")
    return 0


if __name__ == "__main__":
    main()
