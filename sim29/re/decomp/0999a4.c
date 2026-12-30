// sys_bg_crc_task @ 0999a4  (194 bytes)

/* Idle-loop hook from sys_scheduler 09a92c: steps 3-region CRC-16/ARC 099f6c while
   0xC088&0x18C6!=0; once boot+prog+cal complete checks v_calram_sig 0xC051/52 (0x69 prod requires
   all 3 valid, 0xA5 dev skips cal CRC), flags 0xC088.15 & v_mon_wdm_flags.5 on mismatch */

void sys_bg_crc_task(void)

{
  char cVar1;
  ushort uVar2;
  
  uVar2 = v_crc_flags;
  if ((uVar2 & 0x18c6) != 0) {
    sys_bg_crc_step();
    uVar2 = v_crc_flags;
    if ((((uVar2 & 0x2000) != 0) && (uVar2 = v_crc_flags, (uVar2 & 0x100) != 0)) &&
       (uVar2 = v_crc_flags, (uVar2 & 8) != 0)) {
      sys_pair8_check(0xc051,0xc052);
      uVar2 = PSW;
      if ((uVar2 & 0x40) == 0) {
        cVar1 = v_calram_sig;
        if (cVar1 == 'i') {
          uVar2 = v_crc_flags;
          if ((((uVar2 & 0x400) == 0) || (uVar2 = v_crc_flags, (uVar2 & 0x20) == 0)) ||
             (uVar2 = v_crc_flags, (uVar2 & 1) == 0)) {
            uVar2 = v_crc_flags;
            v_crc_flags = uVar2 | 0x8000;
            uVar2 = v_mon_wdm_flags;
            v_mon_wdm_flags = uVar2 | 0x20;
            return;
          }
        }
        else {
          cVar1 = v_calram_sig;
          if (cVar1 != -0x5b) {
            uVar2 = DAT_00c0b6;
            DAT_00c0b6 = uVar2 | 4;
            uVar2 = DAT_00c0b8;
            DAT_00c0b8 = uVar2 | 4;
            return;
          }
          uVar2 = v_crc_flags;
          if (((uVar2 & 0x400) == 0) || (uVar2 = v_crc_flags, (uVar2 & 0x20) == 0)) {
            uVar2 = v_crc_flags;
            v_crc_flags = uVar2 | 0x8000;
            uVar2 = v_mon_wdm_flags;
            v_mon_wdm_flags = uVar2 | 0x20;
            return;
          }
        }
      }
      else {
        uVar2 = DAT_00c0b6;
        DAT_00c0b6 = uVar2 | 4;
        uVar2 = DAT_00c0b8;
        DAT_00c0b8 = uVar2 | 4;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0999a4  mov r4,0xc088
0999a8  and r4,#0x18c6
0999ac  cmp r4,#0x0
0999ae  jmpr cc_EQ,0x099a64
0999b0  calls 0x099f6c
0999b4  mov r4,0xc088
0999b8  and r4,#0x2000
0999bc  cmp r4,#0x0
0999be  jmpr cc_EQ,0x099a64
0999c0  mov r4,0xc088
0999c4  and r4,#0x100
0999c8  cmp r4,#0x0
0999ca  jmpr cc_EQ,0x099a64
0999cc  mov r4,0xc088
0999d0  and r4,#0x8
0999d4  cmp r4,#0x0
0999d6  jmpr cc_EQ,0x099a64
0999d8  mov r12,#0xc051
0999dc  mov r13,#0xc052
0999e0  calls 0x09acd8
0999e4  jb 0xff10.0x6,0x099a5a
0999e8  movb RL4,0xc051
0999ec  cmpb RL4,#0x69
0999f0  jmpr cc_NE,0x099a20
0999f2  mov r4,0xc088
0999f6  and r4,#0x400
0999fa  cmp r4,#0x0
0999fc  jmpr cc_EQ,0x099a14
0999fe  mov r4,0xc088
099a02  and r4,#0x20
099a06  cmp r4,#0x0
099a08  jmpr cc_EQ,0x099a14
099a0a  mov r4,0xc088
099a0e  and r4,#0x1
099a10  cmp r4,#0x0
099a12  jmpr cc_NE,0x099a64
099a14  LAB_099a14: mov r4,#0x8000
099a18  or 0xc088,r4
099a1c  bset 0xfd9a.0x5
099a1e  rets
099a20  LAB_099a20: movb RL4,0xc051
099a24  cmpb RL4,#0xa5
099a28  jmpr cc_NE,0x099a4e
099a2a  mov r4,0xc088
099a2e  and r4,#0x400
099a32  cmp r4,#0x0
099a34  jmpr cc_EQ,0x099a42
099a36  mov r4,0xc088
099a3a  and r4,#0x20
099a3e  cmp r4,#0x0
099a40  jmpr cc_NE,0x099a64
099a42  LAB_099a42: mov r4,#0x8000
099a46  or 0xc088,r4
099a4a  bset 0xfd9a.0x5
099a4c  rets
099a4e  LAB_099a4e: mov r4,#0x4
099a50  or 0xc0b6,r4
099a54  or 0xc0b8,r4
099a58  rets
099a5a  LAB_099a5a: mov r4,#0x4
099a5c  or 0xc0b6,r4
099a60  or 0xc0b8,r4
099a64  LAB_099a64: rets
*/
