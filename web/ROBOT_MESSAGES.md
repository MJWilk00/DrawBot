# Messages between the control page and the robot

Version 1, a proposal. It is designed for the recommended ESP32 board, which is not confirmed yet, so it can still change.

The page opens a WebSocket to `ws://<robot address>/ws`. Every message is one line of JSON text with a `type`.
Ignore any type or field you don't know, so that either side can grow later.

## Page to robot

| Message | What the robot does |
| --- | --- |
| `{"type":"hello"}` | Reply with `info`. Sent on every connect. |
| `{"type":"start"}` | Start following the line. |
| `{"type":"stop"}` | Stop the wheels at once. Repeated until `status` says `stopped`, so handle it twice safely. |
| `{"type":"set_color","color":"red"}` | Follow this color. Allowed while moving. |
| `{"type":"ping"}` | Nothing. It shows the page is still there. Sent every second. |
| `{"type":"learn","what":"paper"}` | Only while stopped or lost: remember this as blank paper. |
| `{"type":"learn","what":"line"}` | Only while stopped or lost: remember this as the marker for the selected color. |
| `{"type":"attachment","id":"grabber","action":"grab"}` | Run one action of an attachment. |

## Robot to page

`info`, after `hello` and again whenever an attachment is added or removed:

```json
{"type":"info","name":"DrawBot","version":1,
 "colors":[{"id":"red","name":"Red","hex":"#d92b2b"}],
 "attachments":[{"id":"grabber","name":"Grabber",
   "actions":[{"id":"grab","name":"Scoop and flip"}]}]}
```

The page builds its color and attachment buttons from this list, so a new attachment needs no page change.
The picture also draws the attachment with id `grabber`. Its bucket swings when `state` is `busy` and `distance_cm` is 8 or less
or `null`. The swing is timed, about 5 seconds, and does not show the arm's real angle.
`colors` may be left out: the page then offers red, blue, green and black.

`status`, about 5 times a second, and right after any command:

```json
{"type":"status","state":"following","target":"red","seen":"red","rgb":[214,45,43],
 "distance_cm":34,"attachments":{"grabber":"grab"}}
```

| Field | Meaning |
| --- | --- |
| `state` | `stopped`, `following`, `searching` (line gone, still moving to find it), `lost` (gave up, wheels stopped, needs a new `start`), `blocked` (something in front, waiting), `busy` (waiting while an attachment moves) or `error` |
| `target` | Color id the robot is set to follow |
| `seen` | Color id under the sensor now, or `none` for no line |
| `rgb` | Raw sensor color, each part 0 to 255 |
| `match` | How well the sensor sees the selected color, 0 to 100. Optional. The page shows the teaching buttons only when it is sent, and calls a line lesson good at 80 or more. |
| `error` | Short text saying what failed, with state `error`. Optional. |
| `distance_cm` | Distance to the nearest thing in front, or `null` when nothing is in range |
| `attachments` | Last action finished by each attachment. Leave out if there are none. |

## Rules the robot must keep by itself

1. Start up in `stopped`, and never move before a `start`.
2. Stop the wheels if no message arrives for 3 seconds, or the connection closes. A lost phone must not mean a runaway robot.
3. Stop for obstacles without waiting for the page. When the path clears, go from `blocked` back to `following`.
   The pretend robot stops at 12 cm, like the robot code, which is a placeholder to tune on the real one.
4. After a `stop`, stay stopped until the next `start`, even if the path clears.

## Connecting

Open `index.html`, choose "Connect a real robot" and type its address, or open the page with `?robot=192.168.4.1`.
Open it as a file, or let the robot serve it over plain `http`: then it connects to that robot by itself. Browsers block `ws://` from an `https` page.
The page needs no internet, so it can also run on the robot's own Wi-Fi.
