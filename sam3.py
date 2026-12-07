from collections.abc import Iterable, Iterator
from typing import TypeVar

T = TypeVar("T")


def batch_generator(iterable: Iterable[T], size: int) -> Iterator[list[T]]:
    """Лениво разбивает iterable на подсписки длины size.

    Последний батч может быть короче. Ничего не материализует целиком —
    подходит и для бесконечных итераторов.
    """
    if size <= 0:
        raise ValueError("size должен быть > 0")

    batch: list[T] = []
    for item in iterable:
        batch.append(item)
        if len(batch) == size:
            yield batch
            batch = []  # новый список, чтобы не мутировать уже отданный
    if batch:  # «хвост» — неполный батч
        yield batch


if __name__ == "__main__":
    data = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10]

    for chunk in batch_generator(data, 3):
        print(chunk)
    # [1, 2, 3]
    # [4, 5, 6]
    # [7, 8, 9]
    # [10]

    # Ленивость на бесконечном итераторе:
    from itertools import islice, count

    first_three = list(islice(batch_generator(count(), 4), 3))
    print(first_three)  # [[0,1,2,3], [4,5,6,7], [8,9,10,11]]
