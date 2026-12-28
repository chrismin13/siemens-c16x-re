// FUN_09dc08 @ 09dc08  (34 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_09dc08(void)

{
  DAT_00e027 = 0;
  DAT_00e026 = 0;
  DAT_00e422 = _DAT_0017d8;
  DAT_00e41a = 0;
  DAT_00e41c = 0;
  DAT_00e420 = 0x8000;
  return;
}


/* ---- disassembly ----
09dc08  movb 0xe027,0xff1c
09dc0c  movb 0xe026,0xff1c
09dc10  mov r4,0x17d8
09dc14  mov 0xe422,r4
09dc18  mov 0xe41a,0xff1c
09dc1c  mov 0xe41c,0xff1c
09dc20  mov r5,#0x8000
09dc24  mov 0xe420,r5
09dc28  rets
*/
