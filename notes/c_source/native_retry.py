"""Retry only explicit pre-dispatch invalid-session errors from native MCP."""
from duckstation_http import NativeMCP


class RetryingNativeMCP:
    def __enter__(self):
        self.client=NativeMCP().__enter__()
        return self

    def __exit__(self,*args):
        self.client.__exit__(*args)

    def call(self,name,arguments=None):
        for attempt in range(3):
            try:
                return self.client.call(name,arguments)
            except RuntimeError as error:
                # This JSON-RPC rejection occurs before dispatch. Transport
                # timeouts and other failures are not retried: their outcome
                # could be ambiguous for buttons/steps/boot operations.
                if 'invalid MCP-Session-Id' not in str(error) or attempt==2:
                    raise
                self.client.close()
                self.client=NativeMCP().__enter__()
