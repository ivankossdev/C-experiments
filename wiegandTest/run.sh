#!/bin/bash
make clean && make test

make run                            # поведение идентично прошлому прогону: 5 OK, 0 failed
make run FILE=cards_bad.txt         # идентично: exit 1 у app, "Ошибка 1" нет у make
make check-app FILE=cards_bad.txt   # make: Ошибка 1 (ожидаемо)
make sanitize                       # зелёный