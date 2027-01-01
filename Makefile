CXX = g++
CXXFLAGS = -O3 -fPIC -Wall $(shell pkg-config --cflags Qt6Core)
LDFLAGS = -shared $(shell pkg-config --libs Qt6Core)

TARGET = librabbitkey.so
USER_LIB = $(HOME)/.local/lib/$(TARGET)
SYS_LIB = /usr/local/lib/$(TARGET)

all: $(TARGET)

$(TARGET): librabbitkey.cpp
	$(CXX) $(CXXFLAGS) -shared librabbitkey.cpp -o $(TARGET) $(LDFLAGS)

install-user: $(TARGET)
	mkdir -p $(HOME)/.local/lib
	cp $(TARGET) $(USER_LIB)
	mkdir -p $(HOME)/.config/environment.d
	echo "LD_PRELOAD=$(USER_LIB)" > $(HOME)/.config/environment.d/10-rabbit-key.conf
	mkdir -p $(HOME)/.config/plasma-workspace/env
	printf '#!/bin/sh\nexport LD_PRELOAD="%s$${LD_PRELOAD:+:$$LD_PRELOAD}"\n' "$(USER_LIB)" > $(HOME)/.config/plasma-workspace/env/rabbit_key.sh
	chmod +x $(HOME)/.config/plasma-workspace/env/rabbit_key.sh
	systemctl --user set-environment LD_PRELOAD="$(USER_LIB)"
	@echo "Installed for current user."

install-system: $(TARGET)
	sudo cp $(TARGET) $(SYS_LIB)
	sudo ldconfig
	@echo "Installed system-wide to $(SYS_LIB)."

test: $(TARGET)
	python3 test_rabbit.py

clean:
	rm -f $(TARGET)

.PHONY: all install-user install-system test clean
