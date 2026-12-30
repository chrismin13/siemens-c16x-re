// sys_timer_stop @ 0e87d8  (1 bytes)

/* GAP function: stops T1 and T8 run bits and clears T1IC & ESFR T8IC (exact twin of S75 gap 096594)
    */

void sys_timer_stop(void)

{
  ushort uVar1;
  
  uVar1 = T01CON;
  T01CON = uVar1 & 0xb0ff;
  uVar1 = T78CON;
  T78CON = uVar1 & 0xb0ff;
  uVar1 = T1IC;
  T1IC = uVar1 | 0xff;
  uVar1 = CC2IC;
  CC2IC = uVar1 | 0xff;
  return;
}


/* ---- disassembly ----
*/
