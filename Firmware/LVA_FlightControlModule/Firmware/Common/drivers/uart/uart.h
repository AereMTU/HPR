/**
 * Prints a string to the UART TX with `\r\n` appended. Writes str_len number of characters, or
 * until it reaches a null terminator in the string. On host systems, writing to the UART will
 * instead print to console.
 *
 * Returns the number of characters written, or -1 on error.
 */
int uart_puts(const char* str, int str_len);

/**
 * Writes a single byte to the UART. Returns 1 on success, -1 on failure.
 */
int uart_putc(char c);