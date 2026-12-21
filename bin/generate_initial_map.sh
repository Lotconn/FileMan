#!/bin/sh

export LC_ALL=C

echo "/* Avoid modifying a symbol set after it has been released"
echo "   When adding features in a new release, add a new set"
echo "   Removing features is a breaking change */"
echo
echo "FileMan_${2%%.*} {"
echo "  global:"
objdump -Tj .text "$1" |
	awk 'NF >= 7 {print $7}' |
	awk '/[() ]/ {print "    \"" $0 "\";";} \
      !/[() ]/ {print "    " $0 ";";}' |
	grep -v FileManPrivate |
	sort -g |
	uniq
echo "@tag_symbols_versioned@"
echo "};"
echo
echo "@minor_chain@"
echo "FileMan_$2_PRIVATE_API {"
echo "  global:"
objdump -Tj .text "$1" |
	awk 'NF >= 7 {print $7}' |
	awk '/[() ]/ {print "    \"" $0 "\";";} \
      !/[() ]/ {print "    " $0 ";";}' |
	grep FileManPrivate |
	sort -g |
	uniq
echo "};"
