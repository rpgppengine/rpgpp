#include "edui/syntaxHighlighter.hpp"

#include <vector>

#include "edui/helper.hpp"

static const std::vector<std::string> stringTypes = {"'", "\"", "string_content"};
static const std::vector<std::string> commentTypes = {"--", "comment_content", "[[", "]]"};
static const std::vector<std::string> keywordTypes = {
	"function", "for",	 "if",	"else", "elseif", "do", "while", "goto",   "break_statement",
	"return",	"local", "end", "then", "global", "in", "not",	 "repeat", "until"};
static const std::vector<std::string> operatorTypes = {"#",
													   "%",
													   "&",
													   "=",
													   "+",
													   "-",
													   "+=",
													   "-=",
													   "*",
													   ",",
													   "/",
													   "//",
													   "<",
													   ">",
													   "<=",
													   ">=",
													   "==",
													   "[",
													   "]",
													   "^",
													   "~",
													   "~=",
													   "or",
													   "and",
													   "not",
													   "|",
													   "escape_sequence",
													   "vararg_expression"};
static const std::vector<std::string> literalTypes = {"number", "nil", "true", "false"};

Color edui::SyntaxHighlighter::getColor(const std::string &type, Color &defaultColor) {
	if (stringInArr(type, keywordTypes)) {
		return colors.keyword;
	}
	if (stringInArr(type, operatorTypes)) {
		return colors.operatorC;
	}

	if (type == "identifier") {
		return colors.identifier;
	}
	if (stringInArr(type, stringTypes)) {
		return colors.string;
	}
	if (stringInArr(type, commentTypes)) {
		return colors.comment;
	}
	if (stringInArr(type, literalTypes)) {
		return colors.number;
	}

	return defaultColor;
}
