#ifndef PLAT_H
#define PLAT_H

#include <QString>

class Plat
{
public:
    Plat();
    Plat(int id, const QString &nom, const QString &description, double prix,
         const QString &categorie, int disponibilite);

    int getId() const;
    void setId(int id);

    QString getNom() const;
    void setNom(const QString &nom);

    QString getDescription() const;
    void setDescription(const QString &description);

    double getPrix() const;
    void setPrix(double prix);

    QString getCategorie() const;
    void setCategorie(const QString &categorie);

    int getDisponibilite() const;
    void setDisponibilite(int disponibilite);

    // Retourne une chaîne vide si les champs sont valides, sinon le message d'erreur
    QString validerChamps() const;

private:
    int m_id;
    QString m_nom;
    QString m_description;
    double m_prix;
    QString m_categorie;
    int m_disponibilite;
};

#endif // PLAT_H