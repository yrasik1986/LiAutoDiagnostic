#ifndef DTC_DATABASE_H
#define DTC_DATABASE_H

#include <QString>
#include <QHash>

struct DTCCode {
    QString code;
    QString description;
    QString possibleCauses;
    QString solution;
    int severity;
};

class DTCDatabase
{
public:
    static DTCDatabase& instance();
    DTCCode getCodeInfo(const QString& code);
    
private:
    DTCDatabase();
    QHash<QString, DTCCode> m_codes;
};

#endif // DTC_DATABASE_H