#ifndef VMGLUE_H
#define VMGLUE_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// By default, nosry is a 32-bit VM. to make it 64-bit, you can uncomment this line
// #define NOSRY_64BIT

// if you want to disable float support, uncomment this
// #define NOSRY_NO_FLOAT

// Unsigned Integers
typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

// Signed Integers
typedef int8_t   i8;
typedef int16_t  i16;
typedef int32_t  i32;
typedef int64_t  i64;

#define MAX_REGS 16
#define MAX_STACK_SIZE 512

#define ROM_SIZE 2048
#define RAM_SIZE 65536

#define VM_MAGIC 0x4D56535A // "ZSVM" in ASCII
#define VM_VERSION 2

// CPU Flags
#define FLAG_ZERO     (1 << 0)
#define FLAG_NEGATIVE (1 << 1)
#define FLAG_CARRY    (1 << 2)
#define FLAG_OVERFLOW (1 << 3)

// Glue Functions
#define FILESTRUCT FILE
#define READFILE   fread
#define WRITFILE   fwrite
#define OPENFILE   fopen
#define CLOSFILE   fclose
#define PUTSFILE   fputs
#define GLUEMALLOC malloc
#define GLUEFREE   free
#define PRINTF     printf

#endif // VMGLUE_H
