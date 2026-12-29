#include "plat.h"

Plat::Plat()
    : m_id(0), m_prix(0.0), m_disponibilite(1)
{
}

Plat::Plat(int id, const QString &nom, const QString &description, double prix,
           const QString &categorie, int disponibilite)
    : m_id(id), m_nom(nom), m_description(description), m_prix(prix),
    m_categorie(categorie), m_disponibilite(disponibilite)
{
}

int Plat::getId() const
{
    return m_id;
}

void Plat::setId(int id)
{
    m_id = id;
}

QString Plat::getNom() const
{
    return m_nom;
}

void Plat::setNom(const QString &nom)
{
    m_nom = nom;
}

QString Plat::getDescription() const
{
    return m_description;
}

void Plat::setDescription(const QString &description)
{
    m_description = description;
}

double Plat::getPrix() const
{
    return m_prix;
}

void Plat::setPrix(double prix)
{
    m_prix = prix;
}

QString Plat::getCategorie() const
{
    return m_categorie;
}

void Plat::setCategorie(const QString &categorie)
{
    m_categorie = categorie;
}

int Plat::getDisponibilite() const
{
    return m_disponibilite;
}

void Plat::setDisponibilite(int disponibilite)
{
    m_disponibilite = disponibilite;
}

QString Plat::validerChamps() const
{
    if (m_nom.trimmed().isEmpty())
        return "Le nom du plat est obligatoire.";

    if (m_nom.length() > 100)
        return "Le nom ne doit pas depasser 100 caracteres.";

    if (m_description.length() > 500)
        return "La description ne doit pas depasser 500 caracteres.";

    if (m_categorie.length() > 50)
        return "La categorie ne doit pas depasser 50 caracteres.";

    if (m_prix < 0)
        return "Le prix ne peut pas etre negatif.";

    return QString();
}