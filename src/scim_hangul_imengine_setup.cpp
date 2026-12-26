/** @file scim_hangul_imengine_setup.cpp
 * implementation of Setup Module of hangul imengine module.
 */

/*
 * Smart Common Input Method
 * 
 * Copyright (C) 2004-2006 Choe Hwanjin
 * Copyright (c) 2004-2006 James Su <suzhe@turbolinux.com.cn>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA 02111-1307, USA
 *
 * $Id: scim_hangul_imengine_setup.cpp,v 1.8 2006/10/23 12:42:47 hwanjin Exp $
 *
 */

#define Uses_SCIM_CONFIG_BASE

#include <gtk/gtk.h>

#ifdef HAVE_CONFIG_H
  #include <config.h>
#endif

#include <cstring>
#include <scim.h>
#include <gtk/scimkeyselection.h>

#ifdef HAVE_GETTEXT
  #include <libintl.h>
  #define _(String) dgettext(GETTEXT_PACKAGE,String)
  #define N_(String) (String)
#else
  #define _(String) (String)
  #define N_(String) (String)
  #define bindtextdomain(Package,Directory)
  #define textdomain(domain)
  #define bind_textdomain_codeset(domain,codeset)
#endif

// libhangul 0.2.0 declares hangul_ic_get_n_keyboards () and friends, which are
// used here, after its extern "C" block ends, so C++ would look for mangled
// names.
extern "C" {
#include <hangul.h>
}

using namespace scim;

#define scim_module_init hangul_imengine_setup_LTX_scim_module_init
#define scim_module_exit hangul_imengine_setup_LTX_scim_module_exit

#define scim_setup_module_create_ui       hangul_imengine_setup_LTX_scim_setup_module_create_ui
#define scim_setup_module_get_category    hangul_imengine_setup_LTX_scim_setup_module_get_category
#define scim_setup_module_get_name        hangul_imengine_setup_LTX_scim_setup_module_get_name
#define scim_setup_module_get_description hangul_imengine_setup_LTX_scim_setup_module_get_description
#define scim_setup_module_load_config     hangul_imengine_setup_LTX_scim_setup_module_load_config
#define scim_setup_module_save_config     hangul_imengine_setup_LTX_scim_setup_module_save_config
#define scim_setup_module_query_changed   hangul_imengine_setup_LTX_scim_setup_module_query_changed


#define SCIM_CONFIG_IMENGINE_HANGUL_USE_DVORAK                  "/IMEngine/Hangul/UseDvorak"
#define SCIM_CONFIG_IMENGINE_HANGUL_SHOW_CANDIDATE_COMMENT      "/IMEngine/Hangul/ShowCandidateComment"
#define SCIM_CONFIG_IMENGINE_HANGUL_HANGUL_HANJA_KEY            "/IMEngine/Hangul/HangulHanjaKey"

#define SCIM_CONFIG_SHOW_CANDIDATE_COMMENT "/IMEngine/Hangul/ShowCandidateComment"
#define SCIM_CONFIG_LAYOUT                 "/IMEngine/Hangul/KeyboardLayout"
#define SCIM_CONFIG_HANGUL_KEY             "/IMEngine/Hangul/HangulKey"
#define SCIM_CONFIG_HANJA_KEY              "/IMEngine/Hangul/HanjaKey"
#define SCIM_CONFIG_HANJA_MODE_KEY         "/IMEngine/Hangul/HanjaModeKey"
#define SCIM_CONFIG_USE_ASCII_MODE         "/IMEngine/Hangul/UseAsciiMode"
#define SCIM_CONFIG_COMMIT_BY_WORD         "/IMEngine/Hangul/CommitByWord"
#define SCIM_CONFIG_AUTO_REORDER           "/IMEngine/Hangul/AutoReorder"

static GtkWidget * create_setup_window ();
static void        load_config (const ConfigPointer &config);
static void        save_config (const ConfigPointer &config);
static bool        query_changed ();

// Module Interface.
extern "C" {
    void scim_module_init (void)
    {
        bindtextdomain (GETTEXT_PACKAGE, SCIM_HANGUL_LOCALEDIR);
        bind_textdomain_codeset(GETTEXT_PACKAGE, "UTF-8");
    }

    void scim_module_exit (void)
    {
    }

    GtkWidget * scim_setup_module_create_ui (void)
    {
        static GtkWidget *setup_ui = NULL;
        if (setup_ui == NULL)
            setup_ui = create_setup_window ();
        return setup_ui;
    }

    String scim_setup_module_get_category (void)
    {
        return String ("IMEngine");
    }

    String scim_setup_module_get_name (void)
    {
        return String (_("Hangul"));
    }

    String scim_setup_module_get_description (void)
    {
        return String (_("A Hangul IMEngine Module."));
    }

    void scim_setup_module_load_config (const ConfigPointer &config)
    {
        load_config (config);
    }

    void scim_setup_module_save_config (const ConfigPointer &config)
    {
        save_config (config);
    }

    bool scim_setup_module_query_changed ()
    {
        return query_changed ();
    }
} // extern "C"

// Internal data structure
struct KeyBindingData
{
    const char *key;
    const char *label;
    const char *title;
    const char *tooltip;
    GtkWidget  *entry;
    GtkWidget  *button;
    String      data;
};

static GtkWidget *keyboard_layout_combo = NULL;
static GtkWidget *use_ascii_mode_button = NULL;
static GtkWidget *commit_by_word_button = NULL;
static GtkWidget *show_candidate_comment_button = NULL;
static GtkWidget *auto_reorder_button = NULL;

static bool __have_changed                 = false;

static KeyBindingData key_bindings[] =
{
    {
        // key
        SCIM_CONFIG_HANGUL_KEY,
        // label
        N_("Hangul keys:"),
        // title
        N_("Select Hangul keys"),
        // tooltip
        N_("The key events to change input mode between hangul and ascii."
           "Click on the button on the right to edit it."),
        // entry
        NULL,
        // button
        NULL,
        // data
        "Hangul,"
        "Shift+space"
    },
    {
        // key
        SCIM_CONFIG_HANJA_KEY,
        // label
        N_("Hangul to Hanja keys:"),
        // title
        N_("Select Hangul to Hanja keys"),
        // tooltip
        N_("The key events to convert Hangul to Hanja character. "
           "Click on the button on the right to edit it."),
        // entry
        NULL,
        // button
        NULL,
        // data
        "Hangul_Hanja,"
        "F9"
    },
    {
        // key
        SCIM_CONFIG_HANJA_MODE_KEY,
        // label
        N_("Hanja Lock keys:"),
        // title
        N_("Select a key to toggle hanja mode keys"),
        // tooltip
        N_("The key events to toggle Hanja mode. "
           "Click on the button on the right to edit it."),
        // entry
        NULL,
        // button
        NULL,
        // data
        ""
    }
};

// Declaration of internal functions.
static void
on_default_editable_changed          (GtkEditable     *editable,
                                      gpointer         user_data);

static void
on_default_toggle_button_toggled     (GtkCheckButton  *checkbutton,
                                      gpointer         user_data);

static void
on_default_key_selection_clicked     (GtkButton       *button,
                                      gpointer         user_data);

static void
on_default_combo_box_changed         (GtkComboBox *combobox,
                                      gpointer     user_data);

#if GTK_CHECK_VERSION(3, 0, 0)
#define gtk_hbox_new(a, b)  gtk_box_new(GTK_ORIENTATION_HORIZONTAL, b)
#define gtk_vbox_new(a, b)  gtk_box_new(GTK_ORIENTATION_VERTICAL, b)
#endif

static void
set_border_width (GtkWidget *widget, int width)
{
    gtk_widget_set_margin_start (widget, width);
    gtk_widget_set_margin_end (widget, width);
    gtk_widget_set_margin_top (widget, width);
    gtk_widget_set_margin_bottom (widget, width);
}

// GTK 4 has no packing options; expanding is a property of the child.
static void
box_pack_start (GtkWidget *box, GtkWidget *child, gboolean expand)
{
    if (gtk_orientable_get_orientation (GTK_ORIENTABLE (box)) == GTK_ORIENTATION_HORIZONTAL)
        gtk_widget_set_hexpand (child, expand);
    else
        gtk_widget_set_vexpand (child, expand);
    gtk_box_append (GTK_BOX (box), child);
}

#if GTK_CHECK_VERSION(2, 12, 0)
static GtkWidget *
create_options_page();

static GtkWidget *
create_keyboard_page();
#else
static GtkWidget *
create_options_page(GtkTooltips *tooltip);

static GtkWidget *
create_keyboard_page(GtkTooltips *tooltip);
#endif

// Function implementations.
#if GTK_CHECK_VERSION(2, 12, 0)
static GtkWidget *
create_options_page()
#else
static GtkWidget *
create_options_page(GtkTooltips *tooltips)
#endif
{
    GtkWidget *vbox;
    GtkWidget *button;

    vbox = gtk_vbox_new (FALSE, 12);
    set_border_width(vbox, 12);

    button = gtk_check_button_new_with_mnemonic (_("_Use ascii input mode"));
    box_pack_start(vbox, button, FALSE);
#if GTK_CHECK_VERSION(2, 12, 0)
    gtk_widget_set_tooltip_text(button,
                          _("Whether to enable to change the input mode "
                            "between hangul and ascii mode."));
#else
    gtk_tooltips_set_tip(tooltips, button,
                          _("Whether to enable to change the input mode "
                            "between hangul and ascii mode."), NULL);
#endif
    g_signal_connect(G_OBJECT(button), "toggled",
                     G_CALLBACK(on_default_toggle_button_toggled), NULL);
    use_ascii_mode_button = button;

    button = gtk_check_button_new_with_mnemonic (_("_Show candidate comment"));
    box_pack_start(vbox, button, FALSE);
#if GTK_CHECK_VERSION(2, 12, 0)
    gtk_widget_set_tooltip_text(button,
            _("Whether to show the comment of candidates or not."));
#else
    gtk_tooltips_set_tip(tooltips, button,
                          _("Whether to show the comment of candidates or not."), NULL);
#endif
    g_signal_connect(G_OBJECT(button), "toggled",
                     G_CALLBACK(on_default_toggle_button_toggled), NULL);
    show_candidate_comment_button = button;

    button = gtk_check_button_new_with_mnemonic (_("_Commit by word"));
    box_pack_start(vbox, button, FALSE);
#if GTK_CHECK_VERSION(2, 12, 0)
    gtk_widget_set_tooltip_text(button,
            _("Whether not to commit until any non-hangul character is inputed."));
#else
    gtk_tooltips_set_tip(tooltips, button,
                          _("Whether not to commit until any non-hangul character is inputed."), NULL);
#endif
    g_signal_connect(G_OBJECT(button), "toggled",
                     G_CALLBACK(on_default_toggle_button_toggled), NULL);
    commit_by_word_button = button;

    /* Automatic reorder */
    button = gtk_check_button_new_with_mnemonic (_("Automatic _reordering"));
    box_pack_start(vbox, button, FALSE);
#if GTK_CHECK_VERSION(2, 12, 0)
    gtk_widget_set_tooltip_text(button,
            _("Whether to reorder jamo automatically, if they are in wrong order."));
#else
    gtk_tooltips_set_tip(tooltips, button,
            _("Whether to reorder jamo automatically, if they are in wrong order."));
#endif
    g_signal_connect(G_OBJECT(button), "toggled",
                     G_CALLBACK(on_default_toggle_button_toggled), NULL);
    auto_reorder_button = button;

    return vbox;
}

#if GTK_CHECK_VERSION(2, 12, 0)
static GtkWidget *
create_keyboard_page()
#else
static GtkWidget *
create_keyboard_page(GtkTooltips *tooltips)
#endif
{
    unsigned int i;

    GtkWidget *vbox1 = gtk_vbox_new(FALSE, 12);
    set_border_width(vbox1, 12);

    GtkWidget *label = gtk_label_new("");
    gtk_label_set_use_markup(GTK_LABEL(label), TRUE);
    gtk_label_set_xalign(GTK_LABEL(label), 0.0);
    gtk_label_set_markup(GTK_LABEL(label),
            _("<span weight=\"bold\">Keyboard layout</span>"));
    box_pack_start(vbox1, label, FALSE);

    GtkWidget *hbox = gtk_hbox_new(FALSE, 0);
    box_pack_start(vbox1, hbox, FALSE);

    label = gtk_label_new("    ");
    box_pack_start(hbox, label, FALSE);

    GtkWidget *vbox2 = gtk_vbox_new(FALSE, 0);
    box_pack_start(hbox, vbox2, FALSE);

#if GTK_CHECK_VERSION(2, 24, 0)
    GtkWidget *combo_box = gtk_combo_box_text_new();
#else
    GtkWidget *combo_box = gtk_combo_box_new_text();
#endif
    box_pack_start(vbox2, combo_box, FALSE);

    unsigned int n = hangul_ic_get_n_keyboards();
    for (i = 0; i < n; i++) {
	const char* name = hangul_ic_get_keyboard_name(i);
#if GTK_CHECK_VERSION(2, 24, 0)
	gtk_combo_box_text_append(GTK_COMBO_BOX_TEXT(combo_box), NULL, name);
#else
	gtk_combo_box_append_text(GTK_COMBO_BOX(combo_box), name);
#endif
    }
    g_signal_connect(G_OBJECT(combo_box), "changed",
                     G_CALLBACK (on_default_combo_box_changed), NULL);
    keyboard_layout_combo = combo_box;


    label = gtk_label_new("");
    gtk_label_set_use_markup(GTK_LABEL(label), TRUE);
    gtk_label_set_xalign(GTK_LABEL(label), 0.0);
    gtk_label_set_markup(GTK_LABEL(label),
            _("<span weight=\"bold\">Key bindings</span>"));
    box_pack_start(vbox1, label, FALSE);

    hbox = gtk_hbox_new(FALSE, 0);
    box_pack_start(vbox1, hbox, FALSE);

    label = gtk_label_new("    ");
    box_pack_start(hbox, label, FALSE);

    vbox2 = gtk_vbox_new(FALSE, 0);
    box_pack_start(hbox, vbox2, TRUE);

    GtkWidget *table = gtk_grid_new ();
    gtk_grid_set_row_spacing (GTK_GRID (table), 8);
    gtk_grid_set_column_spacing (GTK_GRID (table), 8);
    box_pack_start(vbox2, table, FALSE);

    for (i = 0; i < G_N_ELEMENTS(key_bindings); ++ i) {
        label = gtk_label_new (NULL);
        gtk_label_set_text_with_mnemonic (GTK_LABEL (label), _(key_bindings[i].label));
        gtk_label_set_xalign (GTK_LABEL (label), 1.0);
        gtk_widget_set_margin_start (label, 4);
        gtk_widget_set_margin_end (label, 4);
        gtk_grid_attach (GTK_GRID (table), label, 0, i, 1, 1);

        key_bindings[i].entry = gtk_entry_new ();
        gtk_widget_set_hexpand (key_bindings[i].entry, TRUE);
        gtk_grid_attach (GTK_GRID (table), key_bindings[i].entry, 1, i, 1, 1);
        gtk_editable_set_editable (GTK_EDITABLE (key_bindings[i].entry), FALSE);
        gtk_editable_set_text (GTK_EDITABLE (key_bindings[i].entry),
                               key_bindings[i].data.c_str());

        key_bindings[i].button = gtk_button_new_with_label ("...");
        gtk_grid_attach (GTK_GRID (table), key_bindings[i].button, 2, i, 1, 1);
        gtk_label_set_mnemonic_widget (GTK_LABEL (label), key_bindings[i].button);

        g_signal_connect(G_OBJECT(key_bindings[i].button), "clicked",
                         G_CALLBACK (on_default_key_selection_clicked),
                         &key_bindings[i]);
        g_signal_connect(G_OBJECT(key_bindings[i].entry), "changed",
                         G_CALLBACK (on_default_editable_changed), NULL);

#if GTK_CHECK_VERSION(2, 12, 0)
        gtk_widget_set_tooltip_text(key_bindings[i].entry,
                              _(key_bindings[i].tooltip));
#else
        gtk_tooltips_set_tip(tooltips, key_bindings[i].entry,
                              _(key_bindings[i].tooltip), NULL);
#endif
    }

    return vbox1;
}

static GtkWidget *
create_setup_window ()
{
    GtkWidget *notebook;
    GtkWidget *label;
    GtkWidget *page;

#if GTK_CHECK_VERSION(2, 12, 0)
#else
    GtkTooltips *tooltips = gtk_tooltips_new ();
#endif

    // Create the Notebook.
    notebook = gtk_notebook_new ();

    // Create the first page.
#if GTK_CHECK_VERSION(2, 12, 0)
    page = create_keyboard_page();
#else
    page = create_keyboard_page(tooltips);
#endif
    label = gtk_label_new (_("Keyboard"));
    gtk_notebook_append_page (GTK_NOTEBOOK (notebook), page, label);

    // Create the second page.
#if GTK_CHECK_VERSION(2, 12, 0)
    page = create_options_page();
#else
    page = create_options_page(tooltips);
#endif
    label = gtk_label_new (_("Options"));
    gtk_notebook_append_page (GTK_NOTEBOOK (notebook), page, label);

    gtk_notebook_set_current_page(GTK_NOTEBOOK (notebook), 0);

    return notebook;
}

static void
load_config (const ConfigPointer &config)
{
    if (config.null())
        return;

    // keyboard layout option
    String layout = config->read(String(SCIM_CONFIG_LAYOUT), String("2"));
    int n = hangul_ic_get_n_keyboards();
    for (int i = 0; i < n; ++i) {
	const char* id = hangul_ic_get_keyboard_id(i);
	if (layout == id) {
	    gtk_combo_box_set_active(GTK_COMBO_BOX(keyboard_layout_combo), i);
	    break;
	}
    }

    // key bindings
    for (unsigned int i = 0; i < G_N_ELEMENTS(key_bindings); ++ i) {
        String text = 
            config->read (String (key_bindings[i].key), key_bindings[i].data);
        gtk_editable_set_text(GTK_EDITABLE(key_bindings[i].entry), text.c_str());
    }

    bool stat;

    // use ascii input mode
    stat = config->read(String(SCIM_CONFIG_USE_ASCII_MODE), false);
    gtk_check_button_set_active(GTK_CHECK_BUTTON(use_ascii_mode_button), stat);

    // show candidate comment option
    stat = config->read(String(SCIM_CONFIG_SHOW_CANDIDATE_COMMENT), true);
    gtk_check_button_set_active(GTK_CHECK_BUTTON(show_candidate_comment_button), stat);

    // commit by word or not
    stat = config->read(String(SCIM_CONFIG_COMMIT_BY_WORD), false);
    gtk_check_button_set_active(GTK_CHECK_BUTTON(commit_by_word_button), stat);

    // Automatic reordering mode
    stat = config->read(String(SCIM_CONFIG_AUTO_REORDER), true);
    gtk_check_button_set_active(GTK_CHECK_BUTTON(auto_reorder_button), stat);

    __have_changed = false;
}

void
save_config (const ConfigPointer &config)
{
    if (config.null())
        return;

    int no = gtk_combo_box_get_active(GTK_COMBO_BOX(keyboard_layout_combo));
    const char* id = hangul_ic_get_keyboard_id(no);
    String layout = id == NULL ? "2" : id;
    config->write(String(SCIM_CONFIG_LAYOUT), layout);

    for (unsigned int i = 0; i < G_N_ELEMENTS(key_bindings); ++ i) {
        String text = gtk_editable_get_text(GTK_EDITABLE(key_bindings[i].entry));
        config->write(String (key_bindings[i].key), text);
    }

    gboolean stat;

    // use ascii input mode
    stat = gtk_check_button_get_active(GTK_CHECK_BUTTON(use_ascii_mode_button));
    config->write(String(SCIM_CONFIG_USE_ASCII_MODE), (bool)stat);

    // show candidate comment
    stat = gtk_check_button_get_active(GTK_CHECK_BUTTON(show_candidate_comment_button));
    config->write(String(SCIM_CONFIG_SHOW_CANDIDATE_COMMENT), (bool)stat);

    // commit by word or not
    stat = gtk_check_button_get_active(GTK_CHECK_BUTTON(commit_by_word_button));
    config->write(String(SCIM_CONFIG_COMMIT_BY_WORD), (bool)stat);

    // Automatic reordering mode
    stat = gtk_check_button_get_active(GTK_CHECK_BUTTON(auto_reorder_button));
    config->write(String(SCIM_CONFIG_AUTO_REORDER), (bool)stat);

    __have_changed = false;
}

bool
query_changed ()
{
    return __have_changed;
}

static void
on_default_editable_changed (GtkEditable *editable,
                             gpointer     user_data)
{
    __have_changed = true;
}

static void
on_default_toggle_button_toggled (GtkCheckButton  *checkbutton,
                                  gpointer         user_data)
{
    __have_changed = true;
}

static void
on_default_combo_box_changed(GtkComboBox *combobox,
                             gpointer     user_data)
{
    __have_changed = true;
}

static void
on_key_selection_dialog_response (GtkWidget *dialog,
                                  gint       response,
                                  gpointer   user_data)
{
    KeyBindingData *data = static_cast<KeyBindingData *> (user_data);

    if (response == SCIM_KEY_SELECTION_RESPONSE_OK) {
        const gchar *keys = scim_key_selection_dialog_get_keys (
                        SCIM_KEY_SELECTION_DIALOG (dialog));

        if (!keys) keys = "";

        if (strcmp (keys, gtk_editable_get_text (GTK_EDITABLE (data->entry))) != 0)
            gtk_editable_set_text (GTK_EDITABLE (data->entry), keys);
    }

    gtk_window_destroy (GTK_WINDOW (dialog));
}

static void
on_default_key_selection_clicked (GtkButton *button,
                                  gpointer   user_data)
{
    KeyBindingData *data = static_cast<KeyBindingData *> (user_data);

    if (data) {
        GtkWidget *dialog = scim_key_selection_dialog_new (_(data->title));
        GtkRoot   *root   = gtk_widget_get_root (GTK_WIDGET (button));

        scim_key_selection_dialog_set_keys (
            SCIM_KEY_SELECTION_DIALOG (dialog),
            gtk_editable_get_text (GTK_EDITABLE (data->entry)));

        if (root && GTK_IS_WINDOW (root))
            gtk_window_set_transient_for (GTK_WINDOW (dialog), GTK_WINDOW (root));
        gtk_window_set_modal (GTK_WINDOW (dialog), TRUE);
        gtk_window_set_destroy_with_parent (GTK_WINDOW (dialog), TRUE);

        // GTK 4 has no gtk_dialog_run; the result arrives in "response".
        g_signal_connect (dialog, "response",
                          G_CALLBACK (on_key_selection_dialog_response), data);

        gtk_window_present (GTK_WINDOW (dialog));
    }
}

// vi:ts=8:sts=4:sw=4:nowrap:expandtab:
