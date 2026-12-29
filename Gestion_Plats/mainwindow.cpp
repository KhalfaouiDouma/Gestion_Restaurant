#include "mainwindow.h"
#include "plat.h"

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlQueryModel>
#include <QTableView>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QFrame>
#include <QLineEdit>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QCheckBox>
#include <QLabel>
#include <QPushButton>
#include <QMessageBox>
#include <QFileDialog>
#include <QItemSelectionModel>
#include <QTextDocument>
#include <QPdfWriter>
#include <QPageSize>
#include <QVariant>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), m_idSelectionne(-1)
{
    setWindowTitle("Gestion des plats - Restaurant");
    resize(1200, 750);

    creerInterface();
    appliquerStyle();

    if (connecterOracle()) {
        chargerCategories();
        actualiserTableau();
    }
}

bool MainWindow::connecterOracle()
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QODBC");
    db.setDatabaseName("Oracle_Plats");
    db.setUserName("SYSTEM");
    db.setPassword("oracle");

    if (!db.open()) {
        QMessageBox::critical(this, "Erreur de connexion",
                              "Connexion Oracle impossible :\n" + db.lastError().text());
        return false;
    }
    return true;
}

QPushButton *MainWindow::creerBouton(const QString &texte, const QString &nomObjet, QWidget *parent)
{
    QPushButton *bouton = new QPushButton(texte, parent);
    if (!nomObjet.isEmpty())
        bouton->setObjectName(nomObjet);
    return bouton;
}

void MainWindow::creerInterface()
{
    QWidget *central = new QWidget(this);
    central->setObjectName("central");
    setCentralWidget(central);

    QHBoxLayout *layoutPrincipal = new QHBoxLayout(central);
    layoutPrincipal->setContentsMargins(0, 0, 0, 0);
    layoutPrincipal->setSpacing(0);

    // ---------- Barre latérale ----------
    QFrame *barre = new QFrame(central);
    barre->setObjectName("sidebar");
    barre->setFixedWidth(220);

    QVBoxLayout *layoutBarre = new QVBoxLayout(barre);
    layoutBarre->setContentsMargins(15, 25, 15, 25);
    layoutBarre->setSpacing(12);

    QLabel *titreBarre = new QLabel("RESTO\nGESTION DES PLATS", barre);
    titreBarre->setObjectName("titreSidebar");
    titreBarre->setAlignment(Qt::AlignCenter);
    layoutBarre->addWidget(titreBarre);
    layoutBarre->addSpacing(20);

    QPushButton *btnActualiser = creerBouton("Actualiser la liste", "btnSidebar", barre);
    QPushButton *btnStats = creerBouton("Statistiques", "btnSidebar", barre);
    QPushButton *btnExporter = creerBouton("Exporter en PDF", "btnSidebar", barre);
    QPushButton *btnQuitter = creerBouton("Quitter", "btnSidebar", barre);

    layoutBarre->addWidget(btnActualiser);
    layoutBarre->addWidget(btnStats);
    layoutBarre->addWidget(btnExporter);
    layoutBarre->addStretch();
    layoutBarre->addWidget(btnQuitter);

    layoutPrincipal->addWidget(barre);

    // ---------- Zone principale ----------
    QVBoxLayout *layoutMain = new QVBoxLayout();
    layoutMain->setContentsMargins(20, 20, 20, 20);
    layoutMain->setSpacing(12);

    QLabel *titre = new QLabel("Gestion des plats", central);
    titre->setObjectName("titrePrincipal");
    layoutMain->addWidget(titre);

    // Formulaire
    QGroupBox *groupeForm = new QGroupBox("Informations du plat", central);
    QFormLayout *form = new QFormLayout(groupeForm);

    txtNom = new QLineEdit(groupeForm);
    txtNom->setMaxLength(100);
    txtNom->setPlaceholderText("Ex : Couscous royal");

    txtDescription = new QLineEdit(groupeForm);
    txtDescription->setMaxLength(500);
    txtDescription->setPlaceholderText("Ingredients, details...");

    spinPrix = new QDoubleSpinBox(groupeForm);
    spinPrix->setRange(0.0, 999999.99);
    spinPrix->setDecimals(2);

    cmbCategorie = new QComboBox(groupeForm);
    cmbCategorie->setEditable(true);
    cmbCategorie->addItems(QStringList() << "Entrée" << "Plat principal" << "Dessert" << "Boisson");

    chkDisponible = new QCheckBox("Plat disponible", groupeForm);
    chkDisponible->setChecked(true);

    form->addRow("Nom *", txtNom);
    form->addRow("Description", txtDescription);
    form->addRow("Prix * (min. 0)", spinPrix);
    form->addRow("Catégorie", cmbCategorie);
    form->addRow(chkDisponible);

    layoutMain->addWidget(groupeForm);

    // Boutons CRUD
    QHBoxLayout *layoutBoutons = new QHBoxLayout();
    QPushButton *btnAjouter = creerBouton("Ajouter", "", central);
    QPushButton *btnModifier = creerBouton("Modifier", "", central);
    QPushButton *btnSupprimer = creerBouton("Supprimer", "btnSupprimer", central);
    QPushButton *btnVider = creerBouton("Vider les champs", "", central);

    layoutBoutons->addWidget(btnAjouter);
    layoutBoutons->addWidget(btnModifier);
    layoutBoutons->addWidget(btnSupprimer);
    layoutBoutons->addWidget(btnVider);
    layoutMain->addLayout(layoutBoutons);

    // Recherche, filtres et tri
    QGroupBox *groupeFiltres = new QGroupBox("Recherche, filtres et tri", central);
    QHBoxLayout *layoutFiltres = new QHBoxLayout(groupeFiltres);

    txtRecherche = new QLineEdit(groupeFiltres);
    txtRecherche->setPlaceholderText("Rechercher par nom ou categorie...");

    cmbFiltreCategorie = new QComboBox(groupeFiltres);
    cmbFiltreCategorie->addItem("Toutes les catégories");

    cmbFiltreDispo = new QComboBox(groupeFiltres);
    cmbFiltreDispo->addItems(QStringList() << "Tous" << "Disponibles" << "Indisponibles");

    cmbTri = new QComboBox(groupeFiltres);
    cmbTri->addItems(QStringList() << "Trier par nom" << "Trier par prix" << "Trier par catégorie");

    layoutFiltres->addWidget(txtRecherche, 2);
    layoutFiltres->addWidget(cmbFiltreCategorie, 1);
    layoutFiltres->addWidget(cmbFiltreDispo, 1);
    layoutFiltres->addWidget(cmbTri, 1);
    layoutMain->addWidget(groupeFiltres);

    // Tableau
    tableView = new QTableView(central);
    model = new QSqlQueryModel(this);
    tableView->setModel(model);
    tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tableView->setAlternatingRowColors(true);
    tableView->horizontalHeader()->setStretchLastSection(true);
    layoutMain->addWidget(tableView, 1);

    // Statistiques
    lblStatistiques = new QLabel(central);
    lblStatistiques->setObjectName("stats");
    layoutMain->addWidget(lblStatistiques);

    layoutPrincipal->addLayout(layoutMain, 1);

    // ---------- Connexions ----------
    connect(btnAjouter, &QPushButton::clicked, this, &MainWindow::ajouterPlat);
    connect(btnModifier, &QPushButton::clicked, this, &MainWindow::modifierPlat);
    connect(btnSupprimer, &QPushButton::clicked, this, &MainWindow::supprimerPlat);
    connect(btnVider, &QPushButton::clicked, this, &MainWindow::viderFormulaire);

    connect(btnActualiser, &QPushButton::clicked, this, &MainWindow::actualiserTableau);
    connect(btnStats, &QPushButton::clicked, this, &MainWindow::mettreAJourStatistiques);
    connect(btnExporter, &QPushButton::clicked, this, &MainWindow::exporterPdf);
    connect(btnQuitter, &QPushButton::clicked, this, &QWidget::close);

    connect(txtRecherche, &QLineEdit::textChanged, this, &MainWindow::actualiserTableau);
    connect(cmbFiltreCategorie, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::actualiserTableau);
    connect(cmbFiltreDispo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::actualiserTableau);
    connect(cmbTri, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::actualiserTableau);

    connect(tableView->selectionModel(), &QItemSelectionModel::currentRowChanged,
            this, &MainWindow::onLigneSelectionnee);
}

void MainWindow::appliquerStyle()
{
    QString qss = R"(
        QWidget { color: #111111; }
        QWidget#central { background-color: #f4f4f4; }
        QFrame#sidebar { background-color: #111111; }
        QLabel#titreSidebar { color: #ffffff; font-size: 18px; font-weight: bold; }
        QLabel#titrePrincipal { color: #111111; font-size: 24px; font-weight: bold; }
        QLabel#stats { background-color: #111111; color: #ffffff; padding: 10px; border-radius: 6px; font-size: 13px; }
        QGroupBox { font-weight: bold; color: #111111; border: 2px solid #d00000; border-radius: 6px; margin-top: 12px; background-color: #ffffff; }
        QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 5px; color: #d00000; }
        QLabel, QCheckBox { color: #111111; background-color: transparent; }
        QLineEdit, QComboBox, QDoubleSpinBox { color: #111111; background-color: #ffffff; border: 1px solid #111111; border-radius: 4px; padding: 5px; selection-background-color: #d00000; selection-color: #ffffff; }
        QComboBox QAbstractItemView { color: #111111; background-color: #ffffff; selection-background-color: #d00000; selection-color: #ffffff; }
        QPushButton { background-color: #d00000; color: #ffffff; border: none; border-radius: 6px; padding: 8px 14px; font-weight: bold; }
        QPushButton:hover { background-color: #900000; }
        QPushButton#btnSidebar { background-color: #1e1e1e; color: #ffffff; text-align: left; padding: 10px; }
        QPushButton#btnSidebar:hover { background-color: #d00000; }
        QPushButton#btnSupprimer { background-color: #111111; }
        QPushButton#btnSupprimer:hover { background-color: #d00000; }
        QTableView { color: #111111; background-color: #ffffff; alternate-background-color: #f0f0f0; gridline-color: #cccccc; selection-background-color: #d00000; selection-color: #ffffff; }
        QHeaderView::section { background-color: #111111; color: #ffffff; padding: 6px; border: none; font-weight: bold; }
    )";
    setStyleSheet(qss);
}

void MainWindow::chargerCategories()
{
    QSqlQuery requete;
    if (!requete.exec("SELECT DISTINCT CATEGORIE FROM PLAT WHERE CATEGORIE IS NOT NULL ORDER BY CATEGORIE"))
        return;

    QString ancienne = cmbFiltreCategorie->currentText();

    cmbFiltreCategorie->blockSignals(true);
    cmbFiltreCategorie->clear();
    cmbFiltreCategorie->addItem("Toutes les catégories");

    while (requete.next()) {
        QString categorie = requete.value(0).toString();
        cmbFiltreCategorie->addItem(categorie);
        if (cmbCategorie->findText(categorie) == -1)
            cmbCategorie->addItem(categorie);
    }

    int index = cmbFiltreCategorie->findText(ancienne);
    cmbFiltreCategorie->setCurrentIndex(index >= 0 ? index : 0);
    cmbFiltreCategorie->blockSignals(false);
}

Plat MainWindow::lirePlatDuFormulaire() const
{
    Plat plat;
    plat.setNom(txtNom->text().trimmed());
    plat.setDescription(txtDescription->text().trimmed());
    plat.setPrix(spinPrix->value());
    plat.setCategorie(cmbCategorie->currentText().trimmed());
    plat.setDisponibilite(chkDisponible->isChecked() ? 1 : 0);
    return plat;
}

void MainWindow::ajouterPlat()
{
    Plat plat = lirePlatDuFormulaire();
    QString erreur = plat.validerChamps();
    if (!erreur.isEmpty()) {
        QMessageBox::warning(this, "Champs invalides", erreur);
        return;
    }

    QSqlQuery requete;
    requete.prepare("INSERT INTO PLAT (NOM, DESCRIPTION, PRIX, CATEGORIE, DISPONIBILITE) "
                    "VALUES (?, ?, ?, ?, ?)");
    requete.addBindValue(plat.getNom());
    requete.addBindValue(plat.getDescription());
    requete.addBindValue(plat.getPrix());
    requete.addBindValue(plat.getCategorie());
    requete.addBindValue(plat.getDisponibilite());

    if (!requete.exec()) {
        QMessageBox::critical(this, "Erreur", "Ajout impossible :\n" + requete.lastError().text());
        return;
    }

    QMessageBox::information(this, "Succès", "Le plat a été ajouté.");
    viderFormulaire();
    chargerCategories();
    actualiserTableau();
}

void MainWindow::modifierPlat()
{
    if (m_idSelectionne == -1) {
        QMessageBox::warning(this, "Aucune sélection", "Sélectionnez un plat dans le tableau.");
        return;
    }

    Plat plat = lirePlatDuFormulaire();
    plat.setId(m_idSelectionne);
    QString erreur = plat.validerChamps();
    if (!erreur.isEmpty()) {
        QMessageBox::warning(this, "Champs invalides", erreur);
        return;
    }

    QSqlQuery requete;
    requete.prepare("UPDATE PLAT SET NOM = ?, DESCRIPTION = ?, PRIX = ?, CATEGORIE = ?, DISPONIBILITE = ? "
                    "WHERE ID_PLAT = ?");
    requete.addBindValue(plat.getNom());
    requete.addBindValue(plat.getDescription());
    requete.addBindValue(plat.getPrix());
    requete.addBindValue(plat.getCategorie());
    requete.addBindValue(plat.getDisponibilite());
    requete.addBindValue(plat.getId());

    if (!requete.exec()) {
        QMessageBox::critical(this, "Erreur", "Modification impossible :\n" + requete.lastError().text());
        return;
    }

    QMessageBox::information(this, "Succès", "Le plat a été modifié.");
    viderFormulaire();
    chargerCategories();
    actualiserTableau();
}

void MainWindow::supprimerPlat()
{
    if (m_idSelectionne == -1) {
        QMessageBox::warning(this, "Aucune sélection", "Sélectionnez un plat dans le tableau.");
        return;
    }

    QMessageBox::StandardButton reponse = QMessageBox::question(
        this, "Confirmation", "Voulez-vous vraiment supprimer ce plat ?",
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (reponse != QMessageBox::Yes)
        return;

    QSqlQuery requete;
    requete.prepare("DELETE FROM PLAT WHERE ID_PLAT = ?");
    requete.addBindValue(m_idSelectionne);

    if (!requete.exec()) {
        QMessageBox::critical(this, "Erreur", "Suppression impossible :\n" + requete.lastError().text());
        return;
    }

    QMessageBox::information(this, "Succès", "Le plat a été supprimé.");
    viderFormulaire();
    chargerCategories();
    actualiserTableau();
}

void MainWindow::viderFormulaire()
{
    txtNom->clear();
    txtDescription->clear();
    spinPrix->setValue(0.0);
    cmbCategorie->setCurrentText("");
    chkDisponible->setChecked(true);
    tableView->clearSelection();
    m_idSelectionne = -1;
}

void MainWindow::onLigneSelectionnee(const QModelIndex &courant)
{
    if (!courant.isValid()) {
        m_idSelectionne = -1;
        return;
    }

    int ligne = courant.row();
    m_idSelectionne = model->index(ligne, 0).data().toInt();
    txtNom->setText(model->index(ligne, 1).data().toString());
    txtDescription->setText(model->index(ligne, 2).data().toString());
    spinPrix->setValue(model->index(ligne, 3).data().toDouble());
    cmbCategorie->setCurrentText(model->index(ligne, 4).data().toString());
    chkDisponible->setChecked(model->index(ligne, 5).data().toInt() == 1);
}

QString MainWindow::ordreTri() const
{
    switch (cmbTri->currentIndex()) {
    case 1:
        return "PRIX ASC, NOM ASC";
    case 2:
        return "CATEGORIE ASC, NOM ASC";
    default:
        return "NOM ASC";
    }
}

void MainWindow::actualiserTableau()
{
    QString sql = "SELECT ID_PLAT, NOM, DESCRIPTION, PRIX, CATEGORIE, DISPONIBILITE "
                  "FROM PLAT WHERE 1 = 1";
    QVariantList valeurs;

    // Recherche par nom ou catégorie
    QString recherche = txtRecherche->text().trimmed().toUpper();
    if (!recherche.isEmpty()) {
        sql += " AND (UPPER(NOM) LIKE ? OR UPPER(CATEGORIE) LIKE ?)";
        QString motif = "%" + recherche + "%";
        valeurs << motif << motif;
    }

    // Filtre par catégorie
    if (cmbFiltreCategorie->currentIndex() > 0) {
        sql += " AND CATEGORIE = ?";
        valeurs << cmbFiltreCategorie->currentText();
    }

    // Filtre par disponibilité
    if (cmbFiltreDispo->currentIndex() == 1)
        sql += " AND DISPONIBILITE = 1";
    else if (cmbFiltreDispo->currentIndex() == 2)
        sql += " AND DISPONIBILITE = 0";

    // Tri
    sql += " ORDER BY " + ordreTri();

    QSqlQuery requete;
    requete.prepare(sql);
    for (const QVariant &valeur : valeurs)
        requete.addBindValue(valeur);

    if (!requete.exec()) {
        QMessageBox::critical(this, "Erreur", "Lecture impossible :\n" + requete.lastError().text());
        return;
    }

    model->setQuery(requete);
    definirEntetes();
    mettreAJourStatistiques();
}

void MainWindow::definirEntetes()
{
    model->setHeaderData(0, Qt::Horizontal, "ID");
    model->setHeaderData(1, Qt::Horizontal, "Nom");
    model->setHeaderData(2, Qt::Horizontal, "Description");
    model->setHeaderData(3, Qt::Horizontal, "Prix");
    model->setHeaderData(4, Qt::Horizontal, "Catégorie");
    model->setHeaderData(5, Qt::Horizontal, "Disponible (1 = oui)");
}

void MainWindow::mettreAJourStatistiques()
{
    QSqlQuery requete;
    if (requete.exec("SELECT COUNT(*), AVG(PRIX), "
                     "SUM(CASE WHEN DISPONIBILITE = 1 THEN 1 ELSE 0 END) FROM PLAT")
        && requete.next()) {
        int total = requete.value(0).toInt();
        double moyenne = requete.value(1).toDouble();
        int disponibles = requete.value(2).toInt();

        lblStatistiques->setText(
            QString("Total : %1 plat(s)   |   Prix moyen : %2   |   Disponibles : %3")
                .arg(total)
                .arg(moyenne, 0, 'f', 2)
                .arg(disponibles));
    } else {
        lblStatistiques->setText("Statistiques indisponibles.");
    }
}

void MainWindow::exporterPdf()
{
    if (model->rowCount() == 0) {
        QMessageBox::warning(this, "Export impossible", "Aucun plat à exporter.");
        return;
    }

    QString chemin = QFileDialog::getSaveFileName(
        this, "Exporter en PDF", "liste_plats.pdf", "Fichiers PDF (*.pdf)");
    if (chemin.isEmpty())
        return;
    if (!chemin.endsWith(".pdf", Qt::CaseInsensitive))
        chemin += ".pdf";

    QString html = "<h1 style='color:#d00000;'>Liste des plats</h1>";
    html += "<table border='1' cellspacing='0' cellpadding='5' width='100%'>";
    html += "<tr style='background-color:#111111;color:#ffffff;'>";
    for (int c = 0; c < model->columnCount(); ++c)
        html += "<th>" + model->headerData(c, Qt::Horizontal).toString().toHtmlEscaped() + "</th>";
    html += "</tr>";

    for (int r = 0; r < model->rowCount(); ++r) {
        html += "<tr>";
        for (int c = 0; c < model->columnCount(); ++c)
            html += "<td>" + model->index(r, c).data().toString().toHtmlEscaped() + "</td>";
        html += "</tr>";
    }
    html += "</table>";
    html += "<p>" + lblStatistiques->text().toHtmlEscaped() + "</p>";

    QTextDocument document;
    document.setHtml(html);

    QPdfWriter writer(chemin);
    writer.setPageSize(QPageSize(QPageSize::A4));
    document.print(&writer);

    QMessageBox::information(this, "Exportation réussie",
                             "La liste des plats a été exportée :\n" + chemin);
}