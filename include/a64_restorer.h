#ifndef A64_RESTORER_H
#define A64_RESTORER_H

#include <stdint.h>

struct a64_cpt_fpsimd_regs;
struct a64_cpt_elr_spsr_regs;
struct a64_cpt_int_regs;
struct a64_cpt_sp_regs;

uint64_t a64_restorer_entry(uint64_t gcpt_base, uint64_t payload_start,
                            uint64_t payload_end);

void a64_disable_interrupts(void);
uint64_t a64_current_el(void);
void a64_enable_fpsimd_access(void);
void a64_restore_fpsimd(const struct a64_cpt_fpsimd_regs *regs);
void a64_restore_elr_spsr(const struct a64_cpt_elr_spsr_regs *regs);
void a64_restore_gpr_eret(const struct a64_cpt_int_regs *int_regs,
                          const struct a64_cpt_sp_regs *sp_regs,
                          uint64_t pc, uint64_t pstate);
int a64_restore_sysreg(uint16_t encoding, uint64_t value);

void a64_uart_init(void);
void a64_uart_putc(char c);
void a64_uart_puts(const char *s);
void a64_uart_put_hex(uint64_t value);

#endif
