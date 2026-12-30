// crk_diag_inhibit_evt_sync @ 0ab46a  (14 bytes)

/* Called by crk_diag_evt05_teeth 0ab12c: propagates supply/crank inhibit 0xFDF4.7 into CKP
   tooth/sync diag inhibit flags 0xFD2C.9/.8/.7 */

void crk_diag_inhibit_evt_sync(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = v_mon_flags_fd2c;
  uVar3 = v_sys_cfg_flags;
  uVar2 = v_mon_flags_fd2c;
  v_mon_flags_fd2c = uVar2 & 0xfdff | ((uVar3 & 0x80) >> 7) << 9;
  uVar1 = v_mon_flags_fd2c;
  uVar2 = v_mon_flags_fd2c;
  uVar3 = v_mon_flags_fd2c;
  v_mon_flags_fd2c = uVar3 & 0xfeff | ((uVar2 & 0x200) >> 9) << 8;
  uVar1 = v_mon_flags_fd2c;
  uVar2 = v_mon_flags_fd2c;
  uVar3 = v_mon_flags_fd2c;
  v_mon_flags_fd2c = uVar3 & 0xff7f | ((uVar2 & 0x100) >> 8) << 7;
  return;
}


/* ---- disassembly ----
0ab46a  bmov 0xfd2c.0x9,0xfdf4.0x7
0ab46e  bmov 0xfd2c.0x8,0xfd2c.0x9
0ab472  bmov 0xfd2c.0x7,0xfd2c.0x8
0ab476  rets
*/
