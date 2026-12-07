def common_words(text1: str, text2: str) -> set[str]:
    # .lower() — чтобы "Слово" и "слово" считались одним
    # .split() — разбиение по пробелам/переводам строк
    words1 = set(text1.lower().split())
    words2 = set(text2.lower().split())
    return words1 & words2  # пересечение множеств


if __name__ == "__main__":
    t1 = "Кот сидит на окне и смотрит во двор"
    t2 = "Собака и кот играют во дворе"

    print(common_words(t1, t2))  # {'и', 'кот', 'во'}
