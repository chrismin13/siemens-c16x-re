// io_odrv_cyclic @ 097f20  (152 bytes)

/* Refreshes the driver chips every 10 ms (0d5040): reads the knock chip result (09b0ee), sets
   FDCA.8 when pin P6.7 is low (097f26 to 097f38), sends the outputs to chip A (09466c) and chip B
   (09525a). Then it marks in 0xCD27 every injector whose pulse has ended (0xCD28, set by the
   injector interrupts) a pass earlier and whose output status in two answers in a row may be
   believed (F926 and F928 with mask table 0x93164), and collects the fault bits 8, 12, 14, 10 of
   F920 (cylinders 1, 3, 4, 2) in 0xCD50, which nothing reads */

void io_odrv_cyclic(void)

{
  byte bVar1;
  ushort uVar2;
  
  knk_spi_check();
  uVar2 = (PSW & 8) >> 3 ^ 1;
  PSW = PSW & 0xffbf | uVar2 << 6;
  if (uVar2 == 0) {
    v_odrvA_out = v_odrvA_out & 0xfeff;
  }
  else {
    v_odrvA_out = v_odrvA_out | 0x100;
  }
  io_odrvA_frame((P6 & 0x80) >> 7 ^ 1);
  io_odrvB_frame();
  uVar2 = 0;
  do {
    if (((ushort)DAT_00cd29 & 1 << uVar2) != 0) {
      if ((DAT_00f928 & DAT_00f926 & *(ushort *)((uint3)(uVar2 << 1) + 0x93164)) != 0) {
        v_inj_out_seen = v_inj_out_seen | (byte)(1 << uVar2);
      }
      v_inj_pulse_done = v_inj_pulse_done & ~(byte)(1 << uVar2);
    }
    uVar2 = uVar2 + 1;
  } while (uVar2 < 4);
  DAT_00cd29 = v_inj_pulse_done;
  bVar1 = (v_odrvA_fault & 0x100) != 0;
  if ((v_odrvA_fault & 0x1000) != 0) {
    bVar1 = bVar1 | 2;
  }
  if ((v_odrvA_fault & 0x4000) != 0) {
    bVar1 = bVar1 | 4;
  }
  if ((v_odrvA_fault & 0x400) != 0) {
    bVar1 = bVar1 | 8;
  }
  v_odrv_fault4 = v_odrv_fault4 | bVar1;
  return;
}


/* ---- disassembly ----
097f20  calls 0x09b0ee
097f24  mov r12,#0x0
097f26  bmov r12.0x0,0xffcc.0x7
097f2a  xor r12,#0x1
097f2c  bmovn 0xff10.0x6,0xff10.0x3
097f30  jnb 0xff10.0x6,0x097f38
097f34  bset 0xfdca.0x8
097f36  jmpr cc_UC,0x097f3a
097f38  LAB_097f38: bclr 0xfdca.0x8
097f3a  LAB_097f3a: calls 0x09466c
097f3e  calls 0x09525a
097f42  movbz r12,0xcd29
097f46  mov r13,#0x0
097f48  LAB_097f48: mov r14,#0x1
097f4a  shl r14,r13
097f4c  mov r15,r12
097f4e  and r15,r14
097f50  jmpr cc_EQ,0x097f78
097f52  mov r14,r13
097f54  shl r14,#0x1
097f56  mov r15,[r14+#0xb164]
097f5a  mov r14,0xf928
097f5e  and r14,0xf926
097f62  and r14,r15
097f64  jmpr cc_EQ,0x097f6e
097f66  mov r1,#0x1
097f68  shl r1,r13
097f6a  orb 0xcd27,RL1
097f6e  LAB_097f6e: mov r1,#0x1
097f70  shl r1,r13
097f72  cplb RL1
097f74  andb 0xcd28,RL1
097f78  LAB_097f78: add r13,#0x1
097f7a  cmp r13,#0x4
097f7c  jmpr cc_C,0x097f48
097f7e  movb RL1,0xcd28
097f82  movb 0xcd29,RL1
097f86  mov r12,#0x0
097f88  mov r13,0xf920
097f8c  jnb r13.0x8,0x097f92
097f90  mov r12,#0x1
097f92  LAB_097f92: mov r13,0xf920
097f96  jnb r13.0xc,0x097f9c
097f9a  bset r12.0x1
097f9c  LAB_097f9c: mov r13,0xf920
097fa0  jnb r13.0xe,0x097fa6
097fa4  bset r12.0x2
097fa6  LAB_097fa6: mov r13,0xf920
097faa  jnb r13.0xa,0x097fb0
097fae  bset r12.0x3
097fb0  LAB_097fb0: mov r1,r12
097fb2  orb 0xcd50,RL1
097fb6  rets
*/
