// io_odrvA_frame @ 0e6ab2  (322 bytes)

/* Builds & queues SPI TX frame (0xF518..0xF525) for primary 16-ch smart low-side driver ASIC: cmd
   0x90 + 4 output nibbles (0x2x..0x5x from R12), every 100 frames appends config
   0xDF/0xCF/0xEF/0xFF, kicks SSCTIC (S75 09466c) */

void io_odrvA_frame(ushort param_1)

{
  byte bVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  DAT_00f509 = DAT_00f509 + 1;
  DAT_00f50a = DAT_00f50a + '\x01';
  uVar2 = DAT_00f86c;
  DAT_00f86e = uVar2;
  DAT_00f86c = param_1;
  DAT_00f518 = 0x90;
  DAT_00f519 = (byte)param_1 & 0xf | 0x20;
  DAT_00f51a = (byte)((param_1 & 0xf0) >> 4) | 0x30;
  bVar1 = (byte)(param_1 >> 8);
  DAT_00f51b = bVar1 & 0xf | 0x40;
  DAT_00f51c = bVar1 >> 4 | 0x50;
  uVar3 = v_mon_wdm_flags;
  if ((char)((uVar3 & 4) >> 2) == '\x01') {
    DAT_00f51d = DAT_00f508 >> 4 | 0xa0;
    DAT_00f51e = 0xb0;
    DAT_00f525 = 7;
  }
  else if (DAT_00f50a == 'd') {
    DAT_00f50a = '\0';
    DAT_00f51d = 0xb0;
    DAT_00f51e = 0xdf;
    DAT_00f51f = 0xcf;
    DAT_00f520 = 0xef;
    DAT_00f521 = 0xff;
    DAT_00f522 = 0xb0;
    DAT_00f525 = 0xb;
  }
  else if (DAT_00f509 < 0xd) {
    DAT_00f51d = 0xb0;
    DAT_00f525 = 6;
  }
  else {
    DAT_00f509 = 0;
    DAT_00f51d = DAT_00f508 & 0xf | 0x10;
    DAT_00f51e = DAT_00f508 >> 4 | 0xa0;
    DAT_00f51f = 0x70;
    DAT_00f520 = 0xb0;
    DAT_00f525 = 9;
  }
  uVar3 = v_ssc_job_flags;
  v_ssc_job_flags = uVar3 & 0xffdf;
  uVar3 = v_ssc_job_flags;
  v_ssc_job_flags = uVar3 | 0x2000;
  __atomic(2);
  uVar3 = DAT_00fd98;
  if ((uVar3 & 0x800) == 0) {
    uVar3 = SSCTIC;
    SSCTIC = uVar3 & 0xff3f | 0xc0;
  }
  return;
}


/* ---- disassembly ----
0e6ab2  mov [-r0],r6
0e6ab4  subb 0xf509,0xff1e
0e6ab8  subb 0xf50a,0xff1e
0e6abc  mov r4,0xf86c
0e6ac0  mov 0xf86e,r4
0e6ac4  mov 0xf86c,r12
0e6ac8  movb RL4,#0x90
0e6acc  movb 0xf518,RL4
0e6ad0  mov r4,#0xf
0e6ad2  and r4,r12
0e6ad4  movb RL6,RL4
0e6ad6  movb RL4,#0x20
0e6ada  orb RL4,RL6
0e6adc  movb 0xf519,RL4
0e6ae0  mov r4,#0xf0
0e6ae4  and r4,r12
0e6ae6  shr r4,#0x4
0e6ae8  movb RL6,RL4
0e6aea  movb RL4,#0x30
0e6aee  orb RL4,RL6
0e6af0  movb 0xf51a,RL4
0e6af4  mov r4,#0xf00
0e6af8  and r4,r12
0e6afa  shr r4,#0x8
0e6afc  movb RL6,RL4
0e6afe  movb RL4,#0x40
0e6b02  orb RL4,RL6
0e6b04  movb 0xf51b,RL4
0e6b08  mov r4,#0xf000
0e6b0c  and r4,r12
0e6b0e  shr r4,#0xc
0e6b10  movb RL6,RL4
0e6b12  movb RL4,#0x50
0e6b16  orb RL4,RL6
0e6b18  movb 0xf51c,RL4
0e6b1c  movb RL5,#0x0
0e6b1e  bmov r5.0x0,0xfd9a.0x2
0e6b22  cmpb RL5,#0x1
0e6b24  jmpr cc_NE,0x0e6b48
0e6b26  movbz r4,0xf508
0e6b2a  shr r4,#0x4
0e6b2c  movb RL6,RL4
0e6b2e  movb RL4,#0xa0
0e6b32  orb RL4,RL6
0e6b34  movb 0xf51d,RL4
0e6b38  movb RL5,#0xb0
0e6b3c  movb 0xf51e,RL5
0e6b40  movb RL3,#0x7
0e6b42  movb 0xf525,RL3
0e6b46  jmpr cc_UC,0x0e6be2
0e6b48  LAB_0e6b48: movbz r4,0xf50a
0e6b4c  cmp r4,#0x64
0e6b50  jmpr cc_NE,0x0e6b8a
0e6b52  movb 0xf50a,0xff1c
0e6b56  movb RL4,#0xb0
0e6b5a  movb 0xf51d,RL4
0e6b5e  movb RL5,#0xdf
0e6b62  movb 0xf51e,RL5
0e6b66  movb RL3,#0xcf
0e6b6a  movb 0xf51f,RL3
0e6b6e  movb RL2,#0xef
0e6b72  movb 0xf520,RL2
0e6b76  movb 0xf521,0xff1e
0e6b7a  movb RL1,#0xb0
0e6b7e  movb 0xf522,RL1
0e6b82  movb RL4,#0xb
0e6b84  movb 0xf525,RL4
0e6b88  jmpr cc_UC,0x0e6be2
0e6b8a  LAB_0e6b8a: movb RL4,0xf509
0e6b8e  cmpb RL4,#0xd
0e6b92  jmpr cc_C,0x0e6bd4
0e6b94  movb 0xf509,0xff1c
0e6b98  movb RL6,0xf508
0e6b9c  andb RL6,#0xf
0e6ba0  movb RL4,#0x10
0e6ba4  orb RL4,RL6
0e6ba6  movb 0xf51d,RL4
0e6baa  movbz r4,0xf508
0e6bae  shr r4,#0x4
0e6bb0  movb RL6,RL4
0e6bb2  movb RL4,#0xa0
0e6bb6  orb RL4,RL6
0e6bb8  movb 0xf51e,RL4
0e6bbc  movb RL5,#0x70
0e6bc0  movb 0xf51f,RL5
0e6bc4  movb RL3,#0xb0
0e6bc8  movb 0xf520,RL3
0e6bcc  movb RL2,#0x9
0e6bce  movb 0xf525,RL2
0e6bd2  jmpr cc_UC,0x0e6be2
0e6bd4  LAB_0e6bd4: movb RL4,#0xb0
0e6bd8  movb 0xf51d,RL4
0e6bdc  movb RL5,#0x6
0e6bde  movb 0xf525,RL5
0e6be2  LAB_0e6be2: bclr 0xfdbc.0x5
0e6be4  bset 0xfdbc.0xd
0e6be6  atomic #0x2
0e6be8  jb 0xfd98.0xb,0x0e6bf0
0e6bec  bfldl 0xff72,#0xc0,#0xc0
0e6bf0  LAB_0e6bf0: mov r6,[r0+]
0e6bf2  rets
*/
