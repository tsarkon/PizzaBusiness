INSTALL_DIR=`cat ../bin/.pb_install_path`
EXE_TEMP=`cat .pb_output_filename`
EXE=../bin/$(EXE_TEMP)
LDFLAGS= `wx-config --libs` `wx-config --cxxflags` `wx-config --ldflags`

all:
	g++ -std=c++20 *.cpp -w $(CFLAGS) $(LDFLAGS) -o $(EXE)

clean:
	rm -f *.o $(EXE)

install:
	ginstall -m 755 $(EXE) $(INSTALL_DIR)
	ginstall -m 755 ../data/entities.pbd $(INSTALL_DIR)
	ginstall -m 755 ../README $(INSTALL_DIR)
	ginstall -m 755 ../GPL $(INSTALL_DIR)

config:
	cd ../;./installgame.sh
