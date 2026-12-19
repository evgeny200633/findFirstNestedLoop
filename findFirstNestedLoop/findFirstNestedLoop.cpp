#include "findFirstNestedLoop.h"

#include <ctype.h>
#include <string.h>

/*! Пробельные символы, которыми может начинаться строка. */
#define WHITESPACES " \t\r\n"

bool hasKeyword(const char *code, const char *keyword)
{
	// Считать, что фрагмент кода не содержит ключевого слова.
	bool result = false;

	// Находим длину ключевого слова.
	size_t length = strlen(keyword);

	// Проверяем, что фрагмент кода начинается с ключевого слова.
	if (strncmp(code, keyword, length) == 0)
	{
		// Проверяем, что за ключевым словом не следует символ, являющийся частью идентификатора.
		char nextSymbol = code[length]; // Символ, следующий за ключевым словом.
		result = !(isalnum((unsigned char)nextSymbol) || nextSymbol == '_');
	}

	return result;
}

bool isDoWhileTail(const char *code)
{
	// Считать, что фрагмент кода не является хвостом do...while.
	bool result = false;

	// Проверяем, что фрагмент кода содержит ключевое слово "while".
	if (hasKeyword(code, "while"))
	{
		// Находим первую точку с запятой и первый комментарий в фрагменте кода.
		const char *semicolon = strchr(code, ';');
		const char *comment = strstr(code, "//");

		// Проверяем, что фрагмент кода содержит точку с запятой.
		if (semicolon != NULL)
		{
			// Проверяем, что точка с запятой находится до комментария или комментарий отсутствует.
			result = (comment == NULL || semicolon < comment);
		}
	}

	return result;
}

bool isLoopHeader(const char line[MAX_STR_LENGTH])
{
	// Считать, что строка не является заголовком цикла.
	bool isLoop = false;

	// Устанавливаем указатель на начало строки.
	const char *code = line;
	// Пропускаем начальные пробельные символы.
	code += strspn(code, WHITESPACES);

	// Определяем ключевые слова, открывающие цикл.
	const int loopKeywordCount = 3;
	const char *loopKeywords[loopKeywordCount] = { "for", "while", "do" };

	// Проверяем, что строка начинается с ключевого слова, открывающего цикл.
	for (int i = 0; i < loopKeywordCount && !isLoop; i++)
	{
		isLoop = hasKeyword(code, loopKeywords[i]);
	}

	// Проверяем, что строка не является хвостом do...while.
	if (isLoop && isDoWhileTail(code))
	{
		isLoop = false;
	}

	return isLoop;
}

int findLoopHeader(const char text[MAX_STR_COUNT][MAX_STR_LENGTH], int strCount, int startLine)
{
	// Считать индекс текущей строки равным индексу начальной строки.
	int line = startLine;

	// Индекс текущей строки меньше количества строк и текущая строка не является заголовком цикла.
	while (line < strCount && !isLoopHeader(text[line]))
	{
		// Инкрементируем индекс текущей строки.
		line++;
	}

	// Если номер текущей строки равен количеству строк,
	// заголовок цикла не был найден в исходном тексте.
	if (line == strCount)
	{
		line = NO_NESTED_LOOPS;
	}

	return line;
}

int findLoopEnd(const char text[MAX_STR_COUNT][MAX_STR_LENGTH], int strCount, int headerLine)
{
	// Считать индекс текущей строки равным индексу строки заголовка цикла.
	int line = headerLine;
	// Считать, что конец тела цикла не найден.
	bool isBodyEnded = false;
	// Считать текущую глубину вложенности равной нулю.
	int depth = 0;

	// Конец тела цикла не найден и индекс строки меньше количества строк.
	while (!isBodyEnded && line < strCount)
	{
		// Устанавливаем указатель на начало строки.
		const char *code = text[line];
		// Пропускаем начальные пробельные символы.
		code += strspn(code, WHITESPACES);

		char symbol = code[0]; // Текущий символ.

		// Увеличиваем или уменьшаем глубину вложенности,
		// в зависимости от встретившегося символа - открывающей или закрывающей скобки.
		if (symbol == '{')
		{
			depth++;
		}
		else if (symbol == '}')
		{
			depth--;
		}

		// Глубина вложенности равна нулю, и текущий символ является закрывающей скобкой.
		if (depth == 0 && symbol == '}')
		{
			// Найден конец тела цикла.
			isBodyEnded = true;
		}

		// Инкрементируем индекс текущей строки.
		line++;
	}

	// Конец тела цикла не был найден.
	if (!isBodyEnded)
	{
		// Устанавливаем возвращаемое значение равное константе NO_NESTED_LOOPS.
		line = NO_NESTED_LOOPS;
	}

	return line;
}

int findFirstNestedLoop(const char text[MAX_STR_COUNT][MAX_STR_LENGTH], int strCount, int startLine)
{
	// Считать, что вложенный цикл не найден.
	int result = NO_NESTED_LOOPS;

	// Считать индекс текущей строки равным индексу начальной строки.
	int currentLine = startLine;

	// Не найден вложенный цикл и не достигнут конец текста программы.
	while (currentLine < strCount && result == NO_NESTED_LOOPS)
	{
		// Находим заголовок внешнего цикла.
		int outer = findLoopHeader(text, strCount, currentLine);

		// Заголовок внешнего цикла найден.
		if (outer != NO_NESTED_LOOPS)
		{
			// Находим конец тела внешнего цикла.
			int outerEnd = findLoopEnd(text, strCount, outer);

			// Конец тела внешнего цикла найден.
			if (outerEnd != NO_NESTED_LOOPS)
			{
				// Ищем заголовок вложенного цикла внутри тела внешнего цикла.
				result = findLoopHeader(text, outerEnd, outer + 1);

				// Перейти к следующему циклу, если вложенный цикл не найден.
				if (result == NO_NESTED_LOOPS)
				{
					// Отступаем одну строку от конца тела последнего найденного цикла.
					currentLine = outerEnd + 1;
				}
			}
			else
			{
				// Конец тела внешнего цикла не найден.
				// Устанавливаем номер текущей строки равным количеству строк, чтобы прекратить выполнение цикла.
				currentLine = strCount;
			}
		}
		else
		{
			// Внешний цикл не найден.
			// Устанавливаем номер текущей строки равным количеству строк, чтобы прекратить выполнение цикла.
			currentLine = strCount;
		}		
	}

	return result;
}
