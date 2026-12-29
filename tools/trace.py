"""Read a single direction from a KT-RX.csv file. Never opens a serial port."""
import csv
from collections import Counter
import sys
from functools import reduce
from operator import xor

def analyse(rows):
    data = bytes(int(row['hex'], 16) for row in rows)
    stats = Counter()
    for i in range(len(data)):
        f = data[i:i+12]
        if len(f)==12 and f[0]==0x41:
            s = reduce(xor, f)
            stats[('KT?', s)] += 1
        g = data[i:i+13]
        if len(g)==13 and g[-2:] == b'\x32\x0e':
            stats[('LCD?', reduce(xor, g))] += 1
    return stats

if __name__ == '__main__':
    if len(sys.argv)!=2:
        sys.exit('python3 tools/trace.py KT-RX.csv')
    with open(sys.argv[1], newline='', encoding='utf-8-sig') as file:
        rows=list(csv.DictReader(file))
    print(len(rows),'байт. Кандидаты по заголовку KT или окончанию пакета LCD')
    for (name, value), times in analyse(rows).most_common(10):
        print(f'{name}   XOR 0x{value:02X}   {times} шт.')
    print('Сверяй повторяемость на нескольких записях. Совпадение не доказывает формат.')
