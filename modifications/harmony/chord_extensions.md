# Added chord extensions

The new chord types are 11th and 13th. Maximum chord capacity increases from six to seven pitches. The additions use these pitch classes relative to the chord root, in addition to the base quality's triad:

| Extension | Added pitch classes (semitones modulo 12) |
| --- | --- |
| 11th | 2, 5, 10 |
| 13th | 2, 5, 9, 10 |

The matching new C++ mask expressions, present in the harmony and arpeggiator implementations, are:

```cpp
// 11th
(1 << 2) | (1 << 5) | (1 << 10)
// 13th
(1 << 2) | (1 << 5) | (1 << 9) | (1 << 10)
```

These are pitch-class masks, not necessarily literal compound-interval spacing. Duplicate pitch classes collapse for certain chord qualities. The bass logic also recognizes the flat seventh of both extensions. The full upstream tables are not included.
