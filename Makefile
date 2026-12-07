run:
	gcc main.c store_registers.s context_switch.s -o app
	./app