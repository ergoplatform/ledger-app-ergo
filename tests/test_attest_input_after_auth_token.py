import pytest
from ledgered.devices import Device
from ragger.backend.interface import BackendInterface
from ragger.navigator import Navigator

from application_client.ergo_command_sender import ErgoCommandSender
from helpers.data import ADDRESS_0, AUTH_TOKEN, TX_ID
from helpers.nav_helper import confirm_approve
from helpers.tx_builder import TxBuilder
from helpers.unsigned_box import UnsignedBox

def test_attest_input_after_auth_token(device: Device, backend: BackendInterface, navigator: Navigator) -> None:
    if device.is_nano:
        pytest.skip("Nano devices show the application token on a separate screen")

    unsigned_box: UnsignedBox = TxBuilder().input(ADDRESS_0, TX_ID, 0, 1000000000).inputs[0].box

    client = ErgoCommandSender(backend)

    # The first request has an application token, the second one has none
    for token in [AUTH_TOKEN, None]:
        for attested_box in client.attest_input(unsigned_box, token):
            if attested_box != None:
                break

            backend.wait_for_text_on_screen("Confirm Attest Input")
            if token != None:
                backend.wait_for_text_on_screen("Application")
            else:
                backend.wait_for_text_not_on_screen("Application")
            confirm_approve(device, backend, navigator)
