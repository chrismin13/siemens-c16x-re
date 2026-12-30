// fuel_vid_trim_100ms @ 09ae8e  (216 bytes)

/* 100 ms (task 0x26 0d2992): while 0xFD0E.0 active, looks up crank factor 0xE004 (90f7e vs ECT),
   afterstart factor 0xE003 (90f86/90f92 vs IAT,ECT), and run trim 0xE002 (90f9e..90fc2 vs IAT,ECT);
   else sets neutral 0x80/0x80/0 */

void fuel_vid_trim_100ms(void)

{
  short sVar1;
  undefined1 uVar2;
  ushort uVar3;
  undefined1 uVar4;
  
  uVar3 = v_thr_misf_flags;
  if ((uVar3 & 1) == 0) {
    v_fuel_vid_crank_fac = 0x80;
    uVar3 = v_thr_misf_flags;
    v_thr_misf_flags = uVar3 & 0xfffb;
    v_fuel_vid_ast_fac = 0x80;
    uVar3 = v_thr_misf_flags;
    v_thr_misf_flags = uVar3 & 0xfffd;
    v_fuel_vid_run_fac = 0;
  }
  else {
    uVar4 = v_ect;
    uVar4 = lib_map1d_u8_x8(0x4f7e,uVar4);
    v_fuel_vid_crank_fac = uVar4;
    uVar3 = v_thr_misf_flags;
    v_thr_misf_flags = uVar3 | 4;
    uVar3 = v_sys_cfg_flags;
    if ((uVar3 & 8) == 0) {
      uVar2 = v_iat;
      uVar4 = v_ect;
      uVar4 = lib_map2d_u8_x8y8(0x4f92,uVar2,uVar4);
      v_fuel_vid_ast_fac = uVar4;
    }
    else {
      uVar2 = v_iat;
      uVar4 = v_ect;
      uVar4 = lib_map2d_u8_x8y8(0x4f86,uVar2,uVar4);
      v_fuel_vid_ast_fac = uVar4;
    }
    uVar3 = v_thr_misf_flags;
    v_thr_misf_flags = uVar3 | 2;
    uVar3 = v_eng_state_flags;
    if ((uVar3 & 0x8000) == 0) {
      uVar3 = v_sys_cfg_flags;
      if ((uVar3 & 8) != 0) {
        uVar2 = v_iat;
        uVar4 = v_ect;
        uVar4 = lib_map2d_u8_x8y8(0x4f9e,uVar2,uVar4);
        v_fuel_vid_run_fac = uVar4;
        return;
      }
      uVar2 = v_iat;
      uVar4 = v_ect;
      uVar4 = lib_map2d_u8_x8y8(0x4faa,uVar2,uVar4);
      v_fuel_vid_run_fac = uVar4;
      return;
    }
    uVar3 = DAT_00fd78;
    if ((uVar3 & 1) == 0) {
      uVar3 = v_sys_cfg_flags;
      if ((uVar3 & 8) != 0) {
        uVar2 = v_iat;
        uVar4 = v_ect;
        uVar4 = lib_map2d_u8_x8y8(0x4fb6,uVar2,uVar4);
        v_fuel_vid_run_fac = uVar4;
        return;
      }
      uVar2 = v_iat;
      uVar4 = v_ect;
      uVar4 = lib_map2d_u8_x8y8(0x4fc2,uVar2,uVar4);
      v_fuel_vid_run_fac = uVar4;
      return;
    }
    sVar1 = DAT_00d29c;
    if (sVar1 == 0) {
      v_fuel_vid_run_fac = 0;
      uVar3 = v_thr_misf_flags;
      v_thr_misf_flags = uVar3 & 0xfffd;
      return;
    }
  }
  return;
}


/* ---- disassembly ----
09ae8e  jnb 0xfd0e.0x0,0x09af4c
09ae92  mov r12,#0x4f7e
09ae96  movbz r13,0xe30e
09ae9a  calls 0x0979ca
09ae9e  movb 0xe004,RL4
09aea2  bset 0xfd0e.0x2
09aea4  jnb 0xfdf4.0x3,0x09aebe
09aea8  mov r12,#0x4f86
09aeac  movbz r13,0xe311
09aeb0  movbz r14,0xe30e
09aeb4  calls 0x0978a6
09aeb8  movb 0xe003,RL4
09aebc  jmpr cc_UC,0x09aed2
09aebe  LAB_09aebe: mov r12,#0x4f92
09aec2  movbz r13,0xe311
09aec6  movbz r14,0xe30e
09aeca  calls 0x0978a6
09aece  movb 0xe003,RL4
09aed2  LAB_09aed2: bset 0xfd0e.0x1
09aed4  jb 0xfd30.0xf,0x09af08
09aed8  jnb 0xfdf4.0x3,0x09aef2
09aedc  mov r12,#0x4f9e
09aee0  movbz r13,0xe311
09aee4  movbz r14,0xe30e
09aee8  calls 0x0978a6
09aeec  movb 0xe002,RL4
09aef0  rets
09aef2  LAB_09aef2: mov r12,#0x4faa
09aef6  movbz r13,0xe311
09aefa  movbz r14,0xe30e
09aefe  calls 0x0978a6
09af02  movb 0xe002,RL4
09af06  rets
09af08  LAB_09af08: jb 0xfd78.0x0,0x09af3c
09af0c  jnb 0xfdf4.0x3,0x09af26
09af10  mov r12,#0x4fb6
09af14  movbz r13,0xe311
09af18  movbz r14,0xe30e
09af1c  calls 0x0978a6
09af20  movb 0xe002,RL4
09af24  rets
09af26  LAB_09af26: mov r12,#0x4fc2
09af2a  movbz r13,0xe311
09af2e  movbz r14,0xe30e
09af32  calls 0x0978a6
09af36  movb 0xe002,RL4
09af3a  rets
09af3c  LAB_09af3c: mov r4,0xd29c
09af40  cmp r4,#0x0
09af42  jmpr cc_NE,0x09af64
09af44  movb 0xe002,0xff1c
09af48  bclr 0xfd0e.0x1
09af4a  rets
09af4c  LAB_09af4c: movb RL4,#0x80
09af50  movb 0xe004,RL4
09af54  bclr 0xfd0e.0x2
09af56  movb RL5,#0x80
09af5a  movb 0xe003,RL5
09af5e  bclr 0xfd0e.0x1
09af60  movb 0xe002,0xff1c
09af64  LAB_09af64: rets
*/
