#ifndef TEXT_H
#define TEXT_H

// Константы символов
#define chSpace ' '
#define chTab   '\t'
#define chEOL   '\n'
#define chEOT   '\0'

// Глобальные переменные драйвера текста (экспортируемые)
extern int ResetError;
extern const char* Message;

// !!! ВОТ ЭТОЙ СТРОКИ НЕ ХВАТАЛО !!!
extern int Ch; // Экспортируем переменную Ch во внешний мир (включая error.c)

// Прототипы функций управления текстом
void ResetText(void);
void NextCh(void);
void CloseText(void);

// Функция генерации ошибок (с const char* под новые типы)
void Error(const char* Msg);

#endif /* TEXT_H */
