#include "dtc_database.h"

DTCDatabase& DTCDatabase::instance()
{
    static DTCDatabase db;
    return db;
}

DTCDatabase::DTCDatabase()
{
    m_codes["C1131"] = {"C1131", "Датчик высоты передней левой подвески", "Обрыв цепи", "Проверить проводку", 2};
    m_codes["C1132"] = {"C1132", "Датчик высоты передней правой подвески", "Обрыв цепи", "Проверить проводку", 2};
    m_codes["C1140"] = {"C1140", "Компрессор пневмоподвески - перегрев", "Длительная работа", "Дать остыть", 2};
    m_codes["C1160"] = {"C1160", "Утечка в пневматической системе", "Повреждение пневмобаллона", "Проверить герметичность", 3};
}

DTCCode DTCDatabase::getCodeInfo(const QString& code)
{
    if (m_codes.contains(code)) return m_codes[code];
    return {code, "Неизвестный код ошибки", "Требуется диагностика", "Обратитесь к дилеру", 1};
}