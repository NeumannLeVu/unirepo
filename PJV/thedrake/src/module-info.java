module ui {
    requires javafx.controls;
    requires javafx.fxml;

    exports thedrake.ui;
    opens thedrake.ui to javafx.fxml;

    exports thedrake;
    opens thedrake to javafx.fxml;
}