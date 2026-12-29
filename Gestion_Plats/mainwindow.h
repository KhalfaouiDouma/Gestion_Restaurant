#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QModelIndex>

class Plat;
class QSqlQueryModel;
class QTableView;
class QLineEdit;
class QComboBox;
class QDoubleSpinBox;
class QCheckBox;
class QLabel;
class QPushButton;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void ajouterPlat();
    void modifierPlat();
    void supprimerPlat();
    void viderFormulaire();
    void actualiserTableau();
    void mettreAJourStatistiques();
    void exporterPdf();
    void onLigneSelectionnee(const QModelIndex &courant);

private:
    bool connecterOracle();
    void creerInterface();
    void appliquerStyle();
    QPushButton *creerBouton(const QString &texte, const QString &nomObjet, QWidget *parent);
    void chargerCategories();
    void definirEntetes();
    QString ordreTri() const;
    Plat lirePlatDuFormulaire() const;

    // Formulaire
    QLineEdit *txtNom;
    QLineEdit *txtDescription;
    QDoubleSpinBox *spinPrix;
    QComboBox *cmbCategorie;
    QCheckBox *chkDisponible;

    // Recherche, filtres et tri
    QLineEdit *txtRecherche;
    QComboBox *cmbFiltreCategorie;
    QComboBox *cmbFiltreDispo;
    QComboBox *cmbTri;

    // Tableau et statistiques
    QTableView *tableView;
    QSqlQueryModel *model;
    QLabel *lblStatistiques;

    // Id du plat sélectionné dans le tableau (-1 si aucun)
    int m_idSelectionne;
};

#endif // MAINWINDOW_H