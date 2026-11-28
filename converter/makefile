PGN_ABS = /home/abdul/pp/chess/pgndata/downloaded/li-2800-2607.pgn

converter: converter.cpp
	g++ converter.cpp -O2 -o converter
tempStorage:
	mkdir tempStorage
convert: converter tempStorage
	./converter $(PGN_ABS)

deleteAll:
	rm tempStorage/*