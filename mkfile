</$objtype/mkfile

TARG=stardict
CFILES=stardict.c
OFILES=${CFILES:%.c=%.$O}
BIN=$home/bin/$objtype

</sys/src/cmd/mkone

clean:V:
	rm -f [$OS].out *.[$OS] $TARG