#ifndef A64_RESTORER_H
#define A64_RESTORER_H

#include <stdint.h>

struct a64_cpt_fpsimd_regs;
struct a64_cpt_elr_spsr_regs;
struct a64_cpt_int_regs;
struct a64_cpt_pauth_regs;
struct a64_cpt_sp_regs;

uint64_t a64_restorer_entry(uint64_t snapshot_base);

void a64_disable_interrupts(void);
uint64_t a64_current_el(void);
uint64_t a64_cpu_has_sve(void);
uint64_t a64_cpu_has_pauth(void);
uint64_t a64_cpu_has_mte(void);
uint64_t a64_cpu_has_sme(void);
void a64_enable_fpsimd_access(void);
void a64_enable_sve_access(void);
void a64_enable_pauth_access(void);
void a64_restore_fpsimd(const struct a64_cpt_fpsimd_regs *regs);
uint64_t a64_set_sve_restore_vl(uint64_t vl_bytes);
uint64_t a64_current_sve_vl(void);
void a64_restore_sve(const void *zregs, const void *pregs, const void *ffr,
                     uint64_t vl_bytes, uint64_t pred_bytes);
void a64_restore_sve_zcr(const uint64_t *zcr_el);
void a64_restore_pauth(const struct a64_cpt_pauth_regs *regs);
void a64_restore_elr_spsr(const struct a64_cpt_elr_spsr_regs *regs);
void a64_restore_gpr_eret(const struct a64_cpt_int_regs *int_regs,
                          const struct a64_cpt_sp_regs *sp_regs,
                          uint64_t pc, uint64_t pstate);

void a64_uart_init(void);
void a64_uart_putc(char c);
void a64_uart_puts(const char *s);
void a64_uart_put_hex(uint64_t value);

#endif
