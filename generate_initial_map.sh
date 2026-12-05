#!/bin/sh

export LC_ALL=C

echo "/* Avoid modifying a symbol set after it has been released"
echo "   When adding features in a new release, add a new set"
echo "   Removing features is a breaking change */"
echo
echo "$2 {"
echo "  global:"
echo "    extern \"C++\" {"
objdump -Tj .text build/RelWithDebInfo/libFileMan.so.3.0.0 |
	awk 'NF >= 7 {print $7}' |
	c++filt |
	awk '/[() ]/ {print "      \"" $0 "\";";} \
      !/[() ]/ {print "      " $0 ";";}' |
	sort -u
echo "    };"
echo "};"
