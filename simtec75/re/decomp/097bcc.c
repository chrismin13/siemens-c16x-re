// sys_memcfg_probe @ 097bcc  (186 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* At start: is a calibration RAM (development ECU) fitted? Writes DEAD BEEF ABAD FACE at 0x70000
   through a temporary memory window and looks for them at 0x78000. Found: FD84.0 = 1, read by
   09b318, 09b334 and 0a8c00. If such RAM does not answer, FD84.0 stays 0 */

void sys_memcfg_probe(void)

{
  if ((((sRam000000 == -0x2153) && (DAT_078002 == -0x4111)) && (DAT_078004 == -0x5453)) &&
     (DAT_078006 == -0x532)) {
    v_nvm_flags = v_nvm_flags | 1;
  }
  _c_hdr_cal_id = 0;
  _DAT_070002 = 0;
  ram0x070004 = 0;
  ram0x070006 = 0;
  ADDRSEL2 = 0x402;
  return;
}


/* ---- disassembly ----
097bcc  mov 0xfe1a,#0x406
097bd0  mov r12,#0xdead
097bd4  mov r13,#0x0
097bd6  mov r14,#0x1c
097bda  extp r14, #0x1
097bdc  mov [r13],r12
097bde  mov r13,#0xbeef
097be2  mov r14,#0x2
097be4  mov r15,#0x1c
097be8  extp r15, #0x1
097bea  mov [r14],r13
097bec  mov r14,#0xabad
097bf0  mov r15,#0x4
097bf2  mov r1,#0x1c
097bf6  extp r1, #0x1
097bf8  mov [r15],r14
097bfa  mov r15,#0xface
097bfe  mov r1,#0x6
097c00  mov r2,#0x1c
097c04  extp r2, #0x1
097c06  mov [r1],r15
097c08  mov r12,#0x0
097c0a  mov r13,#0x1e
097c0e  mov r1,r12
097c10  mov r2,r13
097c12  mov r12,#0x2
097c14  mov r13,#0x1e
097c18  extp r2, #0x1
097c1a  mov r1,[r1]
097c1c  cmp r1,#0xdead
097c20  jmpr cc_NE,0x097c48
097c22  mov r1,r12
097c24  extp r13, #0x1
097c26  mov r1,[r12+]
097c28  cmp r1,#0xbeef
097c2c  jmpr cc_NE,0x097c48
097c2e  mov r1,r12
097c30  extp r13, #0x1
097c32  mov r1,[r12+]
097c34  cmp r1,#0xabad
097c38  jmpr cc_NE,0x097c48
097c3a  mov r1,r12
097c3c  extp r13, #0x1
097c3e  mov r1,[r12+]
097c40  cmp r1,#0xface
097c44  jmpr cc_NE,0x097c48
097c46  bset 0xfd84.0x0
097c48  LAB_097c48: mov r12,0xff1c
097c4c  mov r13,#0x0
097c4e  mov r14,#0x1c
097c52  extp r14, #0x1
097c54  mov [r13],r12
097c56  mov r12,0xff1c
097c5a  mov r13,#0x2
097c5c  mov r14,#0x1c
097c60  extp r14, #0x1
097c62  mov [r13],r12
097c64  mov r12,0xff1c
097c68  mov r13,#0x4
097c6a  mov r14,#0x1c
097c6e  extp r14, #0x1
097c70  mov [r13],r12
097c72  mov r12,0xff1c
097c76  mov r13,#0x6
097c78  mov r14,#0x1c
097c7c  extp r14, #0x1
097c7e  mov [r13],r12
097c80  mov 0xfe1a,#0x402
097c84  rets
*/
