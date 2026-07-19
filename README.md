# piscine-tests

```
cp -r ../completed/c01/* SUT/

gcc assertions.c c_01_main.c $(find ./SUT -name "*.c") -o tests

gcc assertions.c c_02_main.c $(find ./SUT -name "*.c") -o tests
```
