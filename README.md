# GTK+ Examples

## About

GTK+ 2 and Glade examples in C++ from 2008: hello world programs, book exercises, a Glade application template, and a stock gain/loss calculator.

## Context

The programs are practice work for GTK+ 2 and libglade.
The exercise numbers probably come from Andrew Krause's [*Foundations of GTK+ Development*](https://www.oreilly.com/library/view/foundations-of-gtk/9781590597934/) (Apress, 2007).
This is not certain.

Each folder has its own `makefile`. The folders are:

- [`helloworld`](helloworld) and [`helloworld2`](helloworld2): first windows and labels.
- [`exercise_2.1`](exercise_2.1) and [`exercise_2.2`](exercise_2.2): events and widget properties.
- [`template_app`](template_app): a start point for Glade applications.
- [`stocktool`](stocktool): a calculator for stock purchases and sales.

Some files replace code from another project:

- [`stocktool/paramconf.C`](stocktool/paramconf.C) and [`paramconf.H`](stocktool/paramconf.H) are a new configuration file reader. It has the same interface as the reader that it replaces.
- [`template_app/interface_worker.sh`](template_app/interface_worker.sh) is a placeholder script, the same as [`stocktool/interface_worker.sh`](stocktool/interface_worker.sh).

## Hello world

[`helloworld/hello_world.C`](helloworld/hello_world.C) shows an empty window with the title "GTK+ Hello World".

[`helloworld2/hello_world.C`](helloworld2/hello_world.C) adds these items:

- A check that GTK+ starts (`gtk_init_check`).
- A 200 × 100 window with a border.
- A selectable label with bold text.
- Handlers for the `delete_event` and `destroy` signals, so that the program stops when you close the window.

Known limitation:

- In `helloworld`, the program continues to run after you close the window. Stop it with Ctrl+C.

## Exercises 2.1 and 2.2

Both programs show a window with the label "Press any key to swap text."
When you push a key, the program swaps the window title and the label text.
It prints the old and the new values on the terminal.
The `q` key stops the program.

- [`exercise_2.1/example.C`](exercise_2.1/example.C) uses the GTK+ functions `gtk_window_set_title` and `gtk_label_set_text`.
- [`exercise_2.2/example.C`](exercise_2.2/example.C) uses the GObject properties `title` and `label` with `g_object_get` and `g_object_set`. It also connects to `notify::title` and prints a line when the title changes.

## Glade application template

[`template_app`](template_app) is a start point for a Glade application.
[`main.C`](template_app/main.C) loads [`interface.glade`](template_app/interface.glade), connects the signal handlers, and starts the GTK+ main loop with thread support.
The window has the title "Main" and the label "Hello World".

The template also has these functions:

- `call_script` runs `interface_worker.sh` in a child process. It gives the script two placeholder arguments and then the arguments that you give.
- `flush_events` processes the GTK+ events that wait.
- `create_tags` and the two `update_progress_bar` functions are empty.

Known limitation:

- No part of the program calls `call_script`.

## StockTool

[`stocktool`](stocktool) is a Glade application with two panels.

**Buying.** Enter the investment amount, the current price, the anticipated price and the trading fee. Then click **Calculate Buy**. The program calculates:

- Number of shares: (investment amount − trading fee) ÷ current price.
- Gain or loss: whole shares × anticipated price − (investment amount − trading fee).

**Selling.** Enter the purchase worth, the number of shares, the sell price and the trading fee. Then click **Calculate Sell**. The program calculates:

- Purchase price for each share: purchase worth ÷ number of shares.
- Gain or loss: number of shares × sell price − trading fee − purchase worth.

On both panels, a result shows "Error" when the number of shares is zero.
On the Buying panel, it also shows "Error" when the current price or the anticipated price is zero.
An empty input field becomes "0.0" and counts as zero.

At start, the program reads default values from `stocktool.cfg`, if this file exists.
Each line has an entry name and a value, for example:

```
entry_buy_current_price = '12.50'
entry_buy_trading_fee = '9.99'
```

The entry names are in `load_defaults` in [`main.C`](stocktool/main.C).

Known limitations:

- Start the program in the `stocktool` folder. It reads `interface.glade` and `interface_worker.sh` from the current folder, and stops if `interface_worker.sh` is missing.
- The number of shares shows fractions, but the gain or loss on a purchase uses only whole shares.
- The usage text shows a `-d` option for the window size. The program ignores this option.

## Building

The programs need GTK+ 2. `template_app` and `stocktool` also need libglade 2.

1. Go to the folder of the program.
2. Type `make`.

Known limitation:

- The programs were not built or tested with current versions of these libraries.
