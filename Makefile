CLANG  = clang++ -std=c++2b
Gplusplus  = c++ -std=c++23

DropBoxDir = /home/francisco/Dropbox/cpp_code/

loadStringWithFileTextFiles = load_string_with_file.test.cpp load_string_with_file.h

tokenizerTextFiles       = tokenizer.h tokenizer.cpp tokenizer.test.cpp
basic_tokenizerTextFiles = basic_tokenizer.h basic_tokenizer.cpp basic_tokenizer.test.cpp
token_eaterTextFiles     = token_eater.h token_eater.cpp
allTokenizerTextFiles    = $(tokenizerTextFiles) $(basic_tokenizerTextFiles) $(token_eaterTextFiles)

jsvarTextFiles = jsvar.h jsvar.cpp jsvar.test.cpp
jsvarExecFiles = jsvar.sep-comp.test jsvar.test


%: %.cpp
	c++    -std=c++23 $<  -o $@

%.test: %.test.cpp %.h
	g++ -std=c++23 $<  -o $@

%.o: %.cpp %.h
	g++ -DSEPARATE_COMPILATION -std=c++23 --compile $<
#	g++  -std=c++23 -c -std=c++17 $<
%.test.o: %.test.cpp %.h
	g++ -DSEPARATE_COMPILATION -std=c++23 --compile $<

temp: temp.cpp
	c++ -std=c++23 $<  -o $@



NamedType.test: NamedType.test.cpp NamedType.h
	g++ -std=c++23         $<  -o $@
NamedType.byRef.test: NamedType.byRef.test.cpp NamedType.byRef.h
	g++ -std=c++23         $<  -o $@


ESCAPER_SRC = escaper.h escaper.cpp
escaper.test: escaper.test.cpp $(ESCAPER_SRC)
	c++ -std=c++23 $<  -o $@

# Compilation Units 'Level' and 'indent' jointly handle indenation:
Level.h: XML/Level.h
	cp --update XML/Level.h ./
LEVEL_SRC = Level.h
indent.test: indent.test.cpp indent.h $(LEVEL_SRC)
	c++ -std=c++23 $<  -o $@

ID_SRC = id.h
id.test: id.test.cpp $(ID_SRC)
	c++ -std=c++23 $<  -o $@

# define name_validator<>, whose objects validate a name/identifier
name_validator.test: name_validator.test.cpp name_validator.cpp name_validator.h
	g++ -std=c++23         $<  -o $@

load_string_with_file.test: load_string_with_file.test.cpp load_string_with_file.h
	g++ -std=c++23         $<  -o $@



# The 'json' Compilation Unit (not 'JSON') is DEPRECATED!!!
json.test: json.cpp json.h
	g++ -std=c++23         $<  -o $@
# Class information<> stores the source, date and description of an information item
# Classes dataitem and text are then derived from class information
# See C.U. 'registered_key_map'
# C.U. 'infostruct-map' develops struct's metadata and infostruct (metadata + text)
# with a view to testing compilation of large variables into an object file (infostruct-map.o)
information.test: information.cpp information.h json.h json.cpp
	c++ -std=c++23 $<  -o $@

infostruct-map.test.o: infostruct-map.test.cpp infostruct-map.h
	c++ -std=c++23 $< -c -o $@
infostruct-map.o:      infostruct-map.cpp      infostruct-map.h
	c++ -std=c++23 $< -c -o $@
infostruct-map.test: infostruct-map.test.o infostruct-map.o
	c++ -std=c++23 infostruct-map.test.o infostruct-map.o -o $@



UDC.test: UDC.test.cpp UDC.h
	c++ -std=c++23 $<  -o $@
extract-UDC-facets.test: extract-UDC-facets.test.cpp extract-UDC-facets.h extract-UDC-facets.cpp
	c++ -std=c++23 $<  -o $@


regex_map.test: regex_map.test.cpp regex_map.h regex_map.cpp
	c++ -std=c++23 $<  -o $@


ai_set : ai_set.cpp
	c++ -std=c++23 $<  -o $@

# Take a paragraph in as STRING and return a collection of lines,
# each of which reaching as far as possible to the right margin of a page
paragraph: paragraph.h paragraph.main.cpp
	g++ -std=c++2a            paragraph.main.cpp -o $@
# C.U. 'paragraph_in_lines'
paragraph_in_lines.test: paragraph_in_lines.test.cpp paragraph_in_lines.h
	g++ -std=c++23  $<  -o $@


# Lazy Strings are stored in files
# and only recall them if and when needed.
# (This would enable holding large texts in memory.)
lazy_strings.test: lazy_strings.cpp lazy_strings.h
	echo "19 dzogchen and tantra" > zettelkasten.ini
	c++ -std=c++23 $<  -o $@


# EARLY TOKENIZERS:

basic_tokenizer.test: basic_tokenizer.test.cpp basic_tokenizer.h basic_tokenizer.cpp
	g++ -std=c++23 $<  -o $@

istream_variant_queue_tokenizer.debug.test: istream_variant_queue_tokenizer.test.cpp istream_variant_queue_tokenizer.h variant_queue_tokenizer.h
	g++ -std=c++23 -DDEBUG $<  -o $@
istream_variant_queue_tokenizer.test:  istream_variant_queue_tokenizer.test.cpp istream_variant_queue_tokenizer.h variant_queue_tokenizer.h
	g++ -std=c++23         $<  -o $@
string_view_variant_tokenizer.test: string_view_variant_tokenizer.test.cpp string_view_variant_tokenizer.h string_view_variant_tokenizer.cpp sense.h
	g++ -std=c++23         $<  -o $@



# JSON Compilation Units:

JSON.test: JSON.test.cpp JSON.h JSON.printer.h JSON.printer.cpp Level.h
JSONtokenizer.test: JSONtokenizer.test.cpp JSONtokenizer.h # Level.h
	g++ -std=c++23         $<  -o $@
JSONParser.test: JSONParser.test.cpp JSONParser.h Level.h
	g++ -std=c++23         $<  -o $@

jsvar.test: jsvar.test.cpp jsvar.h jsvar.cpp
	g++ -std=c++23         $<  -o $@
jsvar.sep-comp.test: jsvar.test.cpp jsvar.h  jsvar.o
	g++ -DSEPARATE_COMPILATION -std=c++23  jsvar.o $<  -o $@


# SOME MORE TOKENIZER COMPILATION UNITS:

tokenizer.test: tokenizer.test.cpp tokenizer.h tokenizer.cpp
	g++ -std=c++23 $<  -o $@
tokenizer.sep-comp.test: tokenizer.o tokenizer.test.o
	g++ -DSEPARATE_COMPILATION -std=c++23 tokenizer.o tokenizer.test.o -o tokenizer.sep-comp.test

WORD_TOKENIZER_SRC = WordTokenizer.h Tokenizer.h
WordTokenizer.test: WordTokenizer.test.cpp $(WORD_TOKENIZER_SRC)
	g++ -std=c++23 $<  -o $@
WordTrimTokenizer.test: WordTrimTokenizer.test.cpp WordTrimTokenizer.h $(WORD_TOKENIZER_SRC)
	g++ -std=c++23 $<  -o $@

TEXT_AND_WIDTH_TOKENIZER = TextAndWidthTokenizer.test.cpp TextAndWidthTokenizer.h
TextAndWidthTokenizer.test: $(TEXT_AND_WIDTH_TOKENIZER)
	g++ -std=c++23 $<  -o $@

UTF8_TOKENIZER = utf8_tokenizer.test.cpp utf8_tokenizer.h
utf8_tokenizer.test: $(UTF8_TOKENIZER)
	g++ -std=c++23 $<  -o $@

CHAR_TOKENIZER_SRC = CharTokenizer.h Tokenizer.h
CharTokenizer.test: CharTokenizer.test.cpp $(CHAR_TOKENIZER_SRC)
	g++ -std=c++23 $<  -o $@

CHAR_XML_TOKENIZER_SRC = $(CHAR_TOKENIZER_SRC) CharXMLTokenizer.h CharXMLTokenizer.cpp
CharXMLTokenizer.test: CharXMLTokenizer.test.cpp     $(CHAR_XML_TOKENIZER_SRC)
	g++ -std=c++23 $<  -o $@
CHAR_ENT_XML_TOKENIZER_SRC = $(CHAR_XML_TOKENIZER_SRC) CharEntXMLTokenizer.h CharEntXMLTokenizer.cpp
CharEntXMLTokenizer.new.test: CharEntXMLTokenizer.test.cpp $(CHAR_ENT_XML_TOKENIZER_SRC) rich.xml
	g++ -std=c++23 $<  -o  $@ -DNEW

CHAR_LIST_TOKENIZER_SRC = $(CHAR_TOKENIZER_SRC) CharListTokenizer.h
CharListTokenizer.test: CharListTokenizer.test.cpp $(CHAR_LIST_TOKENIZER_SRC)
	g++ -std=c++23 $<  -o $@
CharListEscTokenizer.test: CharListEscTokenizer.test.cpp CharListEscTokenizer.h $(CHAR_LIST_TOKENIZER_SRC)
	g++ -std=c++23 $<  -o $@

# NOTE: New version of CharList*Tokenizer is Charlist*Tokenizer (lower-case 'l', Charlist as one word)
CHARLIST_TOKENIZER_SRC = $(CHAR_TOKENIZER_SRC) CharlistTokenizer.h CharlistTokenizer.cpp
CharlistTokenizer.test: CharlistTokenizer.test.cpp $(CHARLIST_TOKENIZER_SRC)
	g++ -std=c++23 $<  -o $@
CHARLIST_EQ_TOKENIZER_SRC = $(CHARLIST_TOKENIZER_SRC) CharlistEQTokenizer.h CharlistEQTokenizer.cpp
CharlistEQTokenizer.test:      CharlistEQTokenizer.test.cpp $(CHARLIST_EQ_TOKENIZER_SRC)
	g++ -std=c++23 $<  -o $@
CharlistEQTokenizer.JSON.test: CharlistEQTokenizer.test.cpp $(CHARLIST_EQ_TOKENIZER_SRC)
	g++ -std=c++23 -DTEST_JSON $<  -o $@


# CONNECTIONS:

CONNECTION_SRC = Connection.h Connection.cpp
Connection.test: Connection.test.cpp $(CONNECTION_SRC)
	g++ -std=c++23         $<  -o $@
JQ_SRC = $(CONNECTION_SRC) jq.h jq.cpp jq.path.h jq.path.cpp
jq.test: jq.test.cpp $(JQ_SRC)
	g++ -std=c++23         $<  -o $@
INET_CONNECTION_SRC = $(CONNECTION_SRC) AuthConnection.h InetConnection.h
CouchDB.test: CouchDB.test.cpp CouchDB.cpp CouchDB.h $(INET_CONNECTION_SRC)
	g++ -std=c++23         $<  -o $@
CouchDB.debug.test: CouchDB.test.cpp CouchDB.cpp CouchDB.h $(INET_CONNECTION_SRC)
	g++ -std=c++23 -DDEBUG $<  -o $@

SQLITE_SRC= SQLDataBase.h SQLite.h SQLite.cpp
SQLite.test: SQLite.test.cpp $(SQLITE_SRC)
	g++ -std=c++23         $<  -o $@




REVERSIBLE_MAP_SRC = ReversibleMap.h ReversibleMap.cpp NamedType.h
ReversibleMap.map.test:            ReversibleMap.test.cpp $(REVERSIBLE_MAP_SRC)
	g++ -std=c++23 -DUSE_MAP              $<  -o $@
ReversibleMap.map.DEBUG.test:      ReversibleMap.test.cpp $(REVERSIBLE_MAP_SRC)
	g++ -std=c++23 -DUSE_MAP      -DDEBUG $<  -o $@
ReversibleMap.multimap.test:       ReversibleMap.test.cpp $(REVERSIBLE_MAP_SRC)
	g++ -std=c++23 -DUSE_MULTIMAP         $<  -o $@
ReversibleMap.multimap.DEBUG.test: ReversibleMap.test.cpp $(REVERSIBLE_MAP_SRC)
	g++ -std=c++23 -DUSE_MULTIMAP -DDEBUG $<  -o $@
# C.U. 'Bijection' relies on 'ReversibleMap'
Bijection.test: Bijection.test.cpp Bijection.h ReversibleMap.cpp NamedType.h
	g++ -std=c++23  $<  -o $@

Reversible.test: Reversible.test.cpp Reversible.h
	g++ -std=c++23         $<  -o $@
Reversible.redo.test: Reversible.test.cpp Reversible.h
	g++ -std=c++23 -DTEST_REDO_CHANGE $<  -o $@
Reversible.undo.test: Reversible.test.cpp Reversible.h
	g++ -std=c++23 -DTEST_UNDO_CHANGE $<  -o $@




GRAPH_SEARCH_SRC = GraphSearch.cpp GraphSearch.h
GRAPH_BFSEARCH_SRC = $(GRAPH_SEARCH_SRC) BFGraphSearch.cpp BFGraphSearch.h

BFGraphSearch.test: BFGraphSearch.test.cpp $(GRAPH_BFSEARCH_SRC)
	g++ -std=c++23 $<  -o $@

GRAPH_DFSEARCH_SRC = $(GRAPH_SEARCH_SRC) DFGraphSearch.cpp DFGraphSearch.h
DFGraphSearch.test: DFGraphSearch.test.cpp $(GRAPH_DFSEARCH_SRC)
	g++ -std=c++23 $<  -o $@


DEPENDENCY_MANAGER_SRC = DependencyManager.h DependencyManager.cpp
DependencyManager.test: DependencyManager.test.cpp $(DEPENDENCY_MANAGER_SRC)
	g++ -std=c++23  $<  -o $@



POSTSCRIPT_BASE_SRC = PostScript_base.h PostScript_base.cpp $(DEPENDENCY_MANAGER_SRC)
PostScript_base.test: PostScript_base.test.cpp $(POSTSCRIPT_BASE_SRC)
	g++ -std=c++23  $<  -o $@

POSTSCRIPT_FILE_SRC = PostScriptFile.h PostScriptFile.cpp POSTSCRIPT_BASE_SRC
PostScriptFile.test: PostScriptFile.test.cpp PostScriptFile.h PostScriptFile.cpp PostScript_base.h
	g++ -std=c++23 -DTEST_UNDO_CHANGE $<  -o $@




BOOSTED_BLOCK_SRC = boosted.block.h boosted.block.cpp
# Annoyingly, separate compilation of slim source still takes a lot of time
# possibly due to the Boost.Geometry burocracy...
boosted.block.o:        $(BOOSTED_BLOCK_SRC) boosted.block_diagram.h NamedType.h
	date
	g++ -DSEPARATE_COMPILATION -std=c++23 -c boosted.block.cpp
	date
boosted.block.test.o: boosted.block.test.cpp boosted.block_diagram.h NamedType.h boosted.block.h
	date
	g++ -DSEPARATE_COMPILATION -std=c++23 -c boosted.block.test.cpp
	date
boosted.block.test: boosted.block.o boosted.block.test.o
	g++  boosted.block.o boosted.block.test.o -o $@
boosted.block.sep-comp.test: boosted.block.test.cpp $(BOOSTED_BLOCK_SRC) boosted.block_diagram.h boosted.block.o
	g++ -DSEPARATE_COMPILATION -std=c++23  boosted.block.o $<  -o $@



BOOSTLIKE_SRC       = NamedType.h boost-like.point.h boost-like.block-diagram.h
BOOSTLIKE_BOX_SRC   = $(BOOSTLIKE_SRC)     boost-like.box.h
BOOSTLIKE_BLOCK_SRC = $(BOOSTLIKE_BOX_SRC) boost-like.block.h boosted.block.cpp
boost-like.block.test: boost-like.block.test.cpp $(BOOSTLIKE_BLOCK_SRC)
	g++ -std=c++23  $<  -o $@

BOOSTLIKE_LABELED_BLOCK_SRC = $(BOOSTLIKE_BLOCK_SRC) boost-like.labeled_block.h boost-like.labeled_block.cpp
boost-like.labeled_block.test: boost-like.labeled_block.test.cpp $(BOOSTLIKE_LABELED_BLOCK_SRC)
	g++ -std=c++23  $<  -o $@


XML_PRINT_SRC = XMLprint.h $(LEVEL_SRC)
PRINT_AS_SVG = $(BOOSTLIKE_LABELED_BLOCK_SRC) boost-like.print_as_SVG.h boost-like.print_as_SVG.cpp $(XML_PRINT_SRC)
boost-like.print_as_SVG.test   : boost-like.print_as_SVG.test.cpp    $(PRINT_AS_SVG)
	g++ -std=c++23  $<  -o $@
boost-like.print_labeled_block_as_SVG.test: boost-like.print_labeled_block_as_SVG.test.cpp $(PRINT_AS_SVG)
	g++ -std=c++23  $<  -o $@



SPECIFIC_OSTREAM_SRC = specific_ostream.h specific_ostream.cpp Level.h
specific_ostream.test: specific_ostream.test.cpp $(SPECIFIC_OSTREAM_SRC)
	g++ -std=c++23  $<  -o $@

REGISTERED_KEY_MAP = registered_key_map.h registered_key_map.cpp
registered_key_map.test: registered_key_map.test.cpp $(REGISTERED_KEY_MAP)
	g++ -std=c++23  $<  -o $@
REGISTERED_KEY_MAP_HEALTH = $(REGISTERED_KEY_MAP) registered_key_map.health.h registered_key_map.health.cpp
registered_key_map.health.test: registered_key_map.health.test.cpp $(REGISTERED_KEY_MAP_HEALTH)
	g++ -std=c++23  $<  -o $@

registered_key_map.health.test.o: registered_key_map.health.test.cpp $(REGISTERED_KEY_MAP_HEALTH)
	date
	g++ -DSEPARATE_COMPILATION -std=c++23 -c $<
	date
registered_key_map.health.o:      registered_key_map.health.cpp      $(REGISTERED_KEY_MAP_HEALTH)
	date
	g++ -DSEPARATE_COMPILATION -std=c++23 -c $<
	date
registered_key_map.health.sep-comp.test: registered_key_map.health.test.o registered_key_map.health.o $(REGISTERED_KEY_MAP_HEALTH)
	g++ registered_key_map.health.test.o registered_key_map.health.o -o $@


FILESTRING_SRC = filestring.cpp filestring.h
filestring.test: filestring.test.cpp $(FILESTRING_SRC)
	g++ -std=c++23  $<  -o $@

zero_filestring_handler.test: zero_filestring_handler.test.cpp zero_filestring_handler.h zero_filestring_handler.cpp
	g++ -std=c++23  $<  -o $@

RECORD_DESCRIPTION_SRC = record_description.h record_description.cpp $(ESCAPER_SRC)
record_description.test: record_description.test.cpp $(RECORD_DESCRIPTION_SRC)
	g++ -std=c++23  $<  -o $@
SQL_SRC = SQL.h $(RECORD_DESCRIPTION_SRC) $(TUPLE_ITERATION_SRC)
SQL.test: SQL.test.cpp $(SQL_SRC)
	g++ -std=c++23  $<  -o $@
MAPPED_FIELD_DESCRIPTION_SRC = mapped_field_description.h mapped_field_description.cpp $(RECORD_DESCRIPTION_SRC)
mapped_field_description.test: mapped_field_description.test.cpp $(MAPPED_FIELD_DESCRIPTION_SRC)
	g++ -std=c++23  $<  -o $@


TUPLE_ITERATION_SRC = tuple_iteration.h $(ESCAPER_SRC)
tuple_iteration.test: tuple_iteration.test.cpp $(TUPLE_ITERATION_SRC)
	g++ -std=c++23  $<  -o $@
INDEXED_TABLE_SRC = indexed_table.h indexed_table.cpp $(RECORD_DESCRIPTION_SRC) $(TUPLE_ITERATION_SRC)
indexed_table.test: indexed_table.test.cpp $(INDEXED_TABLE_SRC)
	g++ -std=c++23  $<  -o $@




clean_former:
	$(RM)  bitenum basic_tokenizer xml_tokenizer case-insensitive-string-cmp ai_set test_concepts test_XML
clean:
	$(RM)  a.out *.test temp  paragraph information escaper lazy_strings temp.txt
clean_all:
	make clean_former
	make clean
	rm *.o

save_Makefile_to_Dropbox: Makefile
	cp --update Makefile $(DropBoxDir)Makefile.cpp_code
PRED_FILES = pred.h pred.test.cpp
SAVE_TO_DROPBOX_FILES = $(jsvarTextFiles) $(allTokenizerTextFiles) $(loadStringWithFileTextFiles) $(PRED_FILES)
save_to_Dropbox:
	cp --update *.h *.cpp *.txt $(DropBoxDir)
	cp --update Makefile $(DropBoxDir)Makefile.cpp_code
	cp --update README.*.md README.*.txt $(DropBoxDir)

SUBDIRS = streams/ algorithm/ author_subject_work/ BTree/ concepts_and_type_traits/ examples/\
          filesystem/ graph/ iterator/ lc++/ modules/ programmable_book/ ranges/ regex/\
          serialization/ sockets/ string_examples/ threads/ useful/ zettelkasten/
save_all_to_Dropbox:
	cp --update *.h *.cpp *.txt *.xml $(DropBoxDir)
	cp --update Makefile $(DropBoxDir)Makefile.cpp_code
	cp --update --recursive $(SUBDIRS) $(DropBoxDir)
	mkdir -p $(DropBoxDir)XML/
	cp --update XML/*.h XML/*.cpp XML/*.md XML/*.xml $(DropBoxDir)XML/
	cp --update README.*.md README.*.txt $(DropBoxDir)
