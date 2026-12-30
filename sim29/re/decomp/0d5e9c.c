// thr_adapt_finish_cleanup @ 0d5e9c  (48 bytes)

/* Helper (0d5212): commits limp-home opening 0xF6F2 -> 0xE78C, releases NVM lock via
   nvm_lock_dispatch(1), stops throttle PWM if KL15 off */

void thr_adapt_finish_cleanup(void)

{
  undefined2 uVar1;
  ushort uVar2;
  
  uVar2 = DAT_00fd78;
  DAT_00fd78 = uVar2 & 0xfdff;
  uVar2 = DAT_00fd7a;
  DAT_00fd7a = uVar2 & 0xfdff;
  uVar2 = DAT_00fd78;
  DAT_00fd78 = uVar2 & 0xffbf;
  uVar2 = DAT_00fd7c;
  if ((uVar2 & 1) != 0) {
    uVar1 = DAT_00f6f2;
    sys_ram_csum_write_u16(0xe78c,uVar1);
    uVar2 = DAT_00fd7c;
    DAT_00fd7c = uVar2 & 0xfffe;
  }
  uVar2 = DAT_00fd7a;
  if ((uVar2 & 0x100) != 0) {
    uVar2 = DAT_00fd7a;
    DAT_00fd7a = uVar2 & 0xfeff;
    nvm_lock_dispatch(1);
  }
  uVar2 = DAT_00fdaa;
  if ((uVar2 & 0x1000) == 0) {
    uVar2 = PWMCON0;
    PWMCON0 = uVar2 & 0xfeff;
    io_thr_pwm_stop();
  }
  return;
}


/* ---- disassembly ----
0d5e9c  bclr 0xfd78.0x9
0d5e9e  bclr 0xfd7a.0x9
0d5ea0  bclr 0xfd78.0x6
0d5ea2  jnb 0xfd7c.0x0,0x0d5eb4
0d5ea6  mov r12,#0xe78c
0d5eaa  mov r13,0xf6f2
0d5eae  calls 0x09aa3e
0d5eb2  bclr 0xfd7c.0x0
0d5eb4  LAB_0d5eb4: jnb 0xfd7a.0x8,0x0d5ec0
0d5eb8  bclr 0xfd7a.0x8
0d5eba  mov r12,#0x1
0d5ebc  calls 0x0e82f0
0d5ec0  LAB_0d5ec0: jb 0xfdaa.0xc,0x0d5eca
0d5ec4  bclr 0xff30.0x8
0d5ec6  calls 0x0e6fe8
0d5eca  LAB_0d5eca: rets
*/
