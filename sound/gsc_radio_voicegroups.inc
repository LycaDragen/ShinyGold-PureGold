@ Pure Gold: voicegroups of the POKéGEAR radio songs, converted from pokecrystal by
@ tools/shinygold/music/gsc_to_midi.py (the GB channels on the GBA's CGB channels).

voicegroup197::
	voice_square_1 60, 0, 0, 3, 0, 2, 0, 1
	voice_square_2 60, 0, 2, 0, 2, 0, 1
	voice_square_2 60, 0, 2, 0, 7, 0, 1
	voice_square_2 60, 0, 2, 0, 3, 0, 1
	voice_programmable_wave 60, 0, ProgrammableWaveData_Gsc6, 0, 0, 15, 0
	voice_noise 60, 0, 0, 0, 1, 0, 0

voicegroup198::
	voice_square_1 60, 0, 0, 3, 0, 7, 0, 1
	voice_square_2 60, 0, 0, 0, 4, 0, 1
	voice_square_2 60, 0, 0, 0, 7, 0, 1
	voice_square_2 60, 0, 0, 0, 5, 0, 1
	voice_programmable_wave 60, 0, ProgrammableWaveData_Gsc1, 0, 0, 15, 0

voicegroup199::
	voice_square_1 60, 0, 0, 3, 0, 4, 0, 1
	voice_square_1 60, 0, 0, 3, 0, 3, 0, 1
	voice_square_2 60, 0, 3, 0, 4, 0, 1
	voice_square_2 60, 0, 3, 0, 3, 0, 1
	voice_programmable_wave 60, 0, ProgrammableWaveData_Gsc0, 0, 0, 15, 0

voicegroup200::
	voice_square_1 60, 0, 0, 0, 0, 1, 0, 1
	voice_square_2 60, 0, 1, 0, 1, 0, 1
	voice_programmable_wave 60, 0, ProgrammableWaveData_Gsc6, 0, 0, 15, 0

ProgrammableWaveData_Gsc0::
	.byte 0x02, 0x46, 0x8A, 0xCE, 0xFF, 0xFE, 0xED, 0xDC, 0xCB, 0xA9, 0x87, 0x65, 0x44, 0x33, 0x22, 0x11

ProgrammableWaveData_Gsc1::
	.byte 0x02, 0x46, 0x8A, 0xCE, 0xEF, 0xFF, 0xFE, 0xEE, 0xDD, 0xCB, 0xA9, 0x87, 0x65, 0x43, 0x22, 0x11

ProgrammableWaveData_Gsc6::
	.byte 0x02, 0x46, 0x8A, 0xCE, 0xCB, 0xA9, 0x87, 0x65, 0xFF, 0xFE, 0xED, 0xDC, 0x44, 0x33, 0x22, 0x11
