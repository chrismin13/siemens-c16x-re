// ac_relay_diag_boot_init @ 09d432  (22 bytes)

/* Boot init (0dd90c): reads DTC 0x56 (P0645..P0647) status bit 8 from 0x92678 into
   v_mon_flags_fd18.0 */

ushort ac_relay_diag_boot_init(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar1 = v_mon_flags_fd18;
  uVar3 = PSW;
  uVar2 = v_mon_flags_fd18;
  v_mon_flags_fd18 = uVar2 & 0xfffe | (uVar3 & 0x40) >> 6;
  return *(ushort *)((uint3)((ushort)PTR_DAT_092678 & 0x3fff) + 0xf0000) >> 8 & 1;
}


/* ---- disassembly ----
09d432  mov r4,0x6678
09d436  mov r5,[r4]
09d438  shr r5,#0x8
09d43a  and r5,#0x1
09d43c  cmp r5,#0x0
09d43e  bmovn 0xff10.0x6,0xff10.0x3
09d442  bmov 0xfd18.0x0,0xff10.0x6
09d446  rets
*/
