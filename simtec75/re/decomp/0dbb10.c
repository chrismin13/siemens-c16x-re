// sys_idle_crc_hook @ 0dbb10  (156 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Runs in the idle loop (09790e): works through the checksums of boot block, program and
   calibration (status 0xF3B0, one step 09ad0e at a time). When all three are done it sets 0xE750
   bit 7 (boot), 8 (program), 9 (calibration) for each wrong one, reports P0601 (0b7248) and sets
   FD94.5, which restarts the ECU with code 10. Skipped for the calibration only if byte 0x9004C =
   0xA8 (it is 0xFF) */

void sys_idle_crc_hook(void)

{
  if (((((v_crc_status & 0x18c6) != 0) &&
       (sys_crc_check_a(v_crc_status & 0x18c6), (v_crc_status & 0x100) != 0)) &&
      ((v_crc_status & 0x2000) != 0)) && ((v_crc_status & 8) != 0)) {
    if ((v_crc_status & 0x400) == 0) {
      _v_rom_fault_src = _v_rom_fault_src | 0x80;
      v_mon_status = v_mon_status | 0x20;
    }
    else {
      _v_rom_fault_src = _v_rom_fault_src & 0xff7f;
    }
    if ((v_crc_status & 0x20) == 0) {
      _v_rom_fault_src = _v_rom_fault_src | 0x100;
      v_mon_status = v_mon_status | 0x20;
    }
    else {
      _v_rom_fault_src = _v_rom_fault_src & 0xfeff;
    }
    if (DAT_09004c != -0x58) {
      if ((v_crc_status & 1) == 0) {
        _v_rom_fault_src = _v_rom_fault_src | 0x200;
        v_mon_status = v_mon_status | 0x20;
      }
      else {
        _v_rom_fault_src = _v_rom_fault_src & 0xfdff;
      }
    }
    v_crc_status = v_crc_status & 0xdef7;
    obd_fault_report_rom();
    DAT_00fda6 = DAT_00fda6 & 0xfeff | ((v_flt_status_tmp & 2) >> 1) << 8;
  }
  return;
}


/* ---- disassembly ----
0dbb10  mov r12,0xf3b0
0dbb14  and r12,#0x18c6
0dbb18  jmpa cc_EQ,0x0dbbaa
0dbb1c  calls 0x09ad0e
0dbb20  mov r12,0xf3b0
0dbb24  jnb r12.0x8,0x0dbbaa
0dbb28  jnb r12.0xd,0x0dbbaa
0dbb2c  jnb r12.0x3,0x0dbbaa
0dbb30  jb r12.0xa,0x0dbb40
0dbb34  mov r13,#0x80
0dbb38  or 0xe750,r13
0dbb3c  bset 0xfd94.0x5
0dbb3e  jmpr cc_UC,0x0dbb48
0dbb40  LAB_0dbb40: mov r12,#0xff7f
0dbb44  and 0xe750,r12
0dbb48  LAB_0dbb48: mov r12,#0xdfff
0dbb4c  and 0xf3b0,r12
0dbb50  mov r12,0xf3b0
0dbb54  jb r12.0x5,0x0dbb64
0dbb58  mov r13,#0x100
0dbb5c  or 0xe750,r13
0dbb60  bset 0xfd94.0x5
0dbb62  jmpr cc_UC,0x0dbb6c
0dbb64  LAB_0dbb64: mov r12,#0xfeff
0dbb68  and 0xe750,r12
0dbb6c  LAB_0dbb6c: mov r12,#0xfeff
0dbb70  and 0xf3b0,r12
0dbb74  movb RL1,0x804c
0dbb78  cmpb RL1,#0xa8
0dbb7c  jmpr cc_EQ,0x0dbb9a
0dbb7e  mov r12,0xf3b0
0dbb82  jnb r12.0x0,0x0dbb90
0dbb86  mov r13,#0xfdff
0dbb8a  and 0xe750,r13
0dbb8e  jmpr cc_UC,0x0dbb9a
0dbb90  LAB_0dbb90: mov r12,#0x200
0dbb94  or 0xe750,r12
0dbb98  bset 0xfd94.0x5
0dbb9a  LAB_0dbb9a: mov r12,#0xfff7
0dbb9e  and 0xf3b0,r12
0dbba2  calls 0x0b7248
0dbba6  bmov 0xfda6.0x8,0xfd9c.0x1
0dbbaa  LAB_0dbbaa: rets
*/
