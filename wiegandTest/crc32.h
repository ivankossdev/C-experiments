#ifndef CRC32_H
#define CRC32_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Обновление CRC по очередному блоку.
 * Начинать нужно с 0xFFFFFFFF, а финальный XOR с 0xFFFFFFFF делает crc32().
 * Позволяет считать CRC по частям (поток, файл блоками и т.п.). */
uint32_t crc32_update(uint32_t crc, const uint8_t *data, size_t len);

/* Полный CRC32 буфера. Для len == 0 возвращает 0. data может быть NULL. */
uint32_t crc32(const uint8_t *data, size_t len);

#ifdef __cplusplus
}
#endif

#endif /* CRC32_H */