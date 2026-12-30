// cam_struct_stop @ 0b9874  (40 bytes)

/* Engine-stop reset of phaser mode state (+0x1D/+0x1E/+0x1F=0), thermal re-adapt timer 0xF824=0,
   flags 0xFD40.2/.3/.5 (S75 twin 0bcb4a) */

void cam_struct_stop(void)

{
  short sVar1;
  ushort uVar2;
  
  sVar1 = v_cam_struct_ptr;
  *(undefined1 *)((uint3)(sVar1 + 0x1eU & 0x3fff) + 0xf0000) = 0;
  uVar2 = v_cam_flags_a;
  v_cam_flags_a = uVar2 & 0xffdf;
  DAT_00f824 = 0;
  uVar2 = v_cam_flags_a;
  v_cam_flags_a = uVar2 & 0xfff7;
  uVar2 = v_cam_flags_a;
  v_cam_flags_a = uVar2 & 0xfffb;
  *(undefined1 *)((uint3)(sVar1 + 0x1fU & 0x3fff) + 0xf0000) = 0;
  DAT_00e19c = 0x40;
  *(undefined1 *)((uint3)(sVar1 + 0x1dU & 0x3fff) + 0xf0000) = 0;
  return;
}


/* ---- disassembly ----
0b9874  mov r12,0xcdac
0b9878  movb RL4,#0x0
0b987a  movb [r12+#0x1e],RL4
0b987e  bclr 0xfd40.0x5
0b9880  mov 0xf824,0xff1c
0b9884  bclr 0xfd40.0x3
0b9886  bclr 0xfd40.0x2
0b9888  movb [r12+#0x1f],RL4
0b988c  movb RL4,#0x40
0b9890  movb 0xe19c,RL4
0b9894  movb RL5,#0x0
0b9896  movb [r12+#0x1d],RL5
0b989a  rets
*/
