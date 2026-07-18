#!/bin/sh
VERSION="1.0-beta9"
NUM_FILES_OBJ=`ls -l *.o|wc -l` 
NUM_FILES_CPP=`ls -l src/*.cpp|wc -l`

NUM_PRC=`echo '($NUM_FILES_OBJ/$NUM_FILES_CPP) * 100' | bc -l| cut -f1 -d .`

PATH_DIALOG="/bin/dialog"
if [ ! -x "$PATH_DIALOG" ];then
printf "Error: You don't have dialog installed!\nIf dialog is located somewhere else than $PATH_DIALOG,\nthen modify the PATH_DIALOG variable in the $0 script!\n"
exit 0
fi

export TERM=xterm-color
DEFAULT_PB_PATH="/usr/local/games/pizza-business"
VERSION="1.0-beta9"
printf "Config and installation of Pizza Business $VERSION";

function main() {
dialog --backtitle "Pizza Business $VERSION installation (this UI is considered alpha)" \
       --title "Config" \
       --menu "Make your choice" 13 72 6 \
        1 "Install game (note: might require root access)" \
        2 "Build from sources (note: only partial implementation!)" \
        3 "Change settings ..." \
        4 "Exit" 2> .tempfile
        output=`cat .tempfile`
        rm -f .tempfile

 if [ "$output" = "1" ]; then
        main;
 fi

 if [ "$output" = "2" ]; then

	g++ -c src/bank.cpp -lstdc++ `wx-config --libs` `wx-config --cxxflags` `wx-config --ldflags` | dialog --gauge "compiling bank.cpp ..." 10 40 `echo "($NUM_FILES_OBJ/$NUM_FILES_CPP) * 100" | bc -l| cut -f1 -d .`;
        g++ -c src/city.cpp -lstdc++ `wx-config --libs` `wx-config --cxxflags` `wx-config --ldflags` | dialog --gauge "compiling city.cpp ..." 10 40 `echo "($NUM_FILES_OBJ/$NUM_FILES_CPP) * 100" | bc -l| cut -f1 -d .`; 
        g++ -c src/capp.cpp -lstdc++ `wx-config --libs` `wx-config --cxxflags` `wx-config --ldflags` | dialog --gauge "compiling capp.cpp ..." 10 40 `echo "($NUM_FILES_OBJ/$NUM_FILES_CPP) * 100" | bc -l| cut -f1 -d .`; 
        g++ -c src/contracts.cpp -lstdc++ `wx-config --libs` `wx-config --cxxflags` `wx-config --ldflags` | dialog --gauge "compiling contracts.cpp ..." 10 40 `echo '($NUM_FILES_OBJ/$NUM_FILES_CPP) * 100' | bc -l| cut -f1 -d .`;
        g++ -c src/data.cpp -lstdc++ `wx-config --libs` `wx-config --cxxflags` `wx-config --ldflags` | dialog --gauge "compiling data.cpp ..." 10 40 $NUM_PRC;
        g++ -c src/datapool.cpp -lstdc++ `wx-config --libs` `wx-config --cxxflags` `wx-config --ldflags` | dialog --gauge "compiling datapool.cpp ..." 10 40 $NUM_PRC;
        g++ -c src/datarest.cpp -lstdc++ `wx-config --libs` `wx-config --cxxflags` `wx-config --ldflags` | dialog --gauge "compiling datarest.cpp ..." 10 40 $NUM_PRC;
        g++ -c src/furniture.cpp -lstdc++ `wx-config --libs` `wx-config --cxxflags` `wx-config --ldflags` | dialog --gauge "compiling furniture.cpp ..." 10 40 $NUM_PRC;
        g++ -c src/graph.cpp -lstdc++ `wx-config --libs` `wx-config --cxxflags` `wx-config --ldflags` | dialog --gauge "compiling graph.cpp ..." 10 40 $NUM_PRC;
        g++ -c src/hoverbutton.cpp -lstdc++ `wx-config --libs` `wx-config --cxxflags` `wx-config --ldflags` | dialog --gauge "compiling hoverbutton.cpp ..." 10 40 $NUM_PRC;
        g++ -c src/inifiles.cpp -lstdc++ `wx-config --libs` `wx-config --cxxflags` `wx-config --ldflags` | dialog --gauge "compiling inifiles.cpp ..." 10 40 $NUM_PRC;
        g++ -c src/logger.cpp -lstdc++ `wx-config --libs` `wx-config --cxxflags` `wx-config --ldflags` | dialog --gauge "compiling logger.cpp ..." 10 40 $NUM_PRC;
        g++ -c src/mainframe.cpp -lstdc++ `wx-config --libs` `wx-config --cxxflags` `wx-config --ldflags` | dialog --gauge "compiling mainframe.cpp ..." 10 40 $NUM_PRC;
        g++ -c src/mainmenu.cpp -lstdc++ `wx-config --libs` `wx-config --cxxflags` `wx-config --ldflags` | dialog --gauge "compiling mainmenu.cpp ..." 10 40 $NUM_PRC;
        g++ -c src/pbengine.cpp -lstdc++ `wx-config --libs` `wx-config --cxxflags` `wx-config --ldflags` | dialog --gauge "compiling pbengine.cpp ..." 10 40 $NUM_PRC;
        g++ -c src/pbutils.cpp -lstdc++ `wx-config --libs` `wx-config --cxxflags` `wx-config --ldflags` | dialog --gauge "compiling pbutils.cpp ..." 10 40 $NUM_PRC;
        g++ -c src/pie_chart.cpp -lstdc++ `wx-config --libs` `wx-config --cxxflags` `wx-config --ldflags` | dialog --gauge "compiling pie_chart.cpp ..." 10 40 $NUM_PRC;
        g++ -c src/pizzas.cpp -lstdc++ `wx-config --libs` `wx-config --cxxflags` `wx-config --ldflags` | dialog --gauge "compiling pizzas.cpp ..." 10 40 $NUM_PRC;
        g++ -c src/sim_main.cpp -lstdc++ `wx-config --libs` `wx-config --cxxflags` `wx-config --ldflags` | dialog --gauge "compiling sim_main.cpp ..." 10 40 $NUM_PRC;
        g++ -c src/staff.cpp -lstdc++ `wx-config --libs` `wx-config --cxxflags` `wx-config --ldflags` | dialog --gauge "compiling staff.cpp ..." 10 40 $NUM_PRC;
        g++ -c src/statisticsdialog.cpp -lstdc++ `wx-config --libs` `wx-config --cxxflags` `wx-config --ldflags` | dialog --gauge "compiling statisticsdialog.cpp ..." 10 40 $NUM_PRC;
        g++ -c src/wnd_bank.cpp -lstdc++ `wx-config --libs` `wx-config --cxxflags` `wx-config --ldflags` | dialog --gauge "compiling wnd_bank.cpp ..." 10 40 $NUM_PRC;
        g++ -c src/wnd_buy.cpp -lstdc++ `wx-config --libs` `wx-config --cxxflags` `wx-config --ldflags` | dialog --gauge "compiling wnd_buy.cpp ..." 10 40 $NUM_PRC;
        g++ -c src/wnd_contracts.cpp -lstdc++ `wx-config --libs` `wx-config --cxxflags` `wx-config --ldflags` | dialog --gauge "compiling wnd_contracts.cpp ..." 10 40 $NUM_PRC;
        g++ -c src/wnd_pizza.cpp -lstdc++ `wx-config --libs` `wx-config --cxxflags` `wx-config --ldflags` | dialog --gauge "compiling wnd_pizza.cpp ..." 10 40 $NUM_PRC;
        g++ -c src/wnd_staff.cpp -lstdc++ `wx-config --libs` `wx-config --cxxflags` `wx-config --ldflags` | dialog --gauge "compiling wnd_staff.cpp ..." 10 40 $NUM_PRC;
        g++ -c src/wnd_stats.cpp -lstdc++ `wx-config --libs` `wx-config --cxxflags` `wx-config --ldflags` | dialog --gauge "compiling wnd_stats.cpp ..." 10 40 $NUM_PRC;
 	g++ src/*.o `wx-config --libs` `wx-config --cxxflags` `wx-config --ldflags` -o testgame 
 fi                 
 
 if [ "$output" = "3" ]; then 
        menu_config;          
 fi                    

 if [ "$output" = "4" ]; then
        exit 0;
 fi      

}

function menu_config() {
dialog --backtitle "Pizza Business 1.0-beta9 installation" \
       --title "Config" \
       --menu "Settings" 13 72 6 \
        1 "Install path" \
        2 "Binary output name" \
        3 "*<-- Back" 2> .tempfile
        output=`cat .tempfile`
        rm -f .tempfile

	if [ "$output" = "3" ]; then
		main
	fi

	if [ "$output" = "1" ]; then
        dialog --inputbox "Install path" 10 45 `cat bin/.pb_install_path` 2> .pb_install_path
	menu_config;
	fi

        if [ "$output" = "2" ]; then
        dialog --inputbox "Choose binary output filename: (Do NOT supply paths here - only filename!)" 10 45 `cat bin/.pb_output_filename` 2> .pb_output_filename
        menu_config;
        fi


export PB_PATH
exit 0
} 
main;

